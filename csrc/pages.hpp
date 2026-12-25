// A canonical row stream over a read-only, contiguous file mapping. Pages
// and all file offsets are in input precision. The temporary backing file
// is private to the caller, which owns its descriptor and deletion.
#pragma once
#include "points.hpp"
#include "cover.hpp"
#include <cerrno>
#include <mutex>
#if defined(__linux__)
#include <sys/mman.h>
#include <unistd.h>
#endif

namespace fissure {

class RowPages {
  struct Page {
    i64 first, count;
    Buffer<u8> bytes;
    Page(i64 start, i64 n, i64 stride) : first(start), count(n), bytes(n * stride) {}
  };

 public:
  PilotCover cover;
  static constexpr i64 kBytes = i64{1} << 28;  // one 256 MiB I/O buffer
  RowPages(const Source& s, int file) :
#if defined(__linux__)
      file_(file),
#endif
      n_(s.n), stride_(s.row_stride) {
#if !defined(__linux__)
    (void)file;
#endif
    if (s.ptr || s.index || s.columns || s.table || !s.n || !s.d ||
        s.row_stride != s.d * s.col_stride || (s.dtype != kF32 && s.dtype != kF64) ||
        s.col_stride != (s.dtype == kF32 ? 4 : 8)) throw std::invalid_argument("Expected a dense file mapping.");
    width_ = std::min(n_,std::max<i64>(1,kBytes/stride_));
    pages_ = (n_+width_-1)/width_;
  }

  // The caller has verified this is a read-only file mapping. A page with
  // private edits must never be released this way. The next visit always
  // reloads the same caller-owned bytes, not a path that could change.
  static void retire(const void* data, i64 bytes) {
#if defined(__linux__)
    if (bytes <= 0) return;
    static const auto page = static_cast<std::uintptr_t>(sysconf(_SC_PAGESIZE));
    const auto at = reinterpret_cast<std::uintptr_t>(data);
    const auto skip = at % page;
    const int error = madvise(reinterpret_cast<void*>(at-skip),static_cast<std::size_t>(bytes)+skip,MADV_DONTNEED);
    if (error) throw std::runtime_error("Could not release a read-only input window.");
#else
    (void)data; (void)bytes;
    throw std::runtime_error("File windows are unavailable on this platform.");
#endif
  }

  // Visit the original file in increasing order. The row with local index i
  // has global index first+i. An early failure also releases a mapped page.
  template <class Work>
  void original(const Source& s, Work&& work) const {
    for (i64 first = 0; first<n_; first+=width_) {
      Source part = s;
      part.data = static_cast<const u8*>(s.data) + first*stride_;
      part.n = std::min(width_,n_-first);
      try {
        work(part,first);
      } catch (...) {
        retire(part.data,part.n*stride_);
        throw;
      }
      retire(part.data,part.n*stride_);
    }
  }

  // Many scattered reference visits would pin nearly the whole mapping
  // under a large read-ahead window. Gather once in physical order, then
  // address an immutable copy of just the selected rows in input precision.
  Source references(const Source& s, const u32* ids, i64 count, Buffer<u8>& bytes) const {
    std::vector<std::pair<u32,u32>> at(static_cast<std::size_t>(count));
    for (i64 j=0;j<count;++j) at[j]={ids[j],static_cast<u32>(j)};
    std::sort(at.begin(),at.end());
    bytes.reset(count*stride_);
    i64 j=0;
    original(s,[&](const Source& page,i64 first) {
      while (j<count && at[j].first<first+page.n) {
        std::memcpy(bytes.data()+at[j].second*stride_,static_cast<const u8*>(page.data)+(at[j].first-first)*stride_,stride_);
        ++j;
      }
    });
    Source ref=s;
    ref.n=count; ref.data=bytes.data();
    return ref;
  }

  // Counting-sort the file into page-sized consecutive ranges of canonical
  // positions. Within each range a small index supplies the exact row order;
  // this avoids a second full-file copy and all random writes to the disk.
  void arrange(const Source& s, const u32* order, int threads) {
    where_.reset(n_);
    Buffer<u32> rank(n_);
    parallel_for(n_,1<<16,threads,[&](i64 lo,i64 hi,int) {
      for (i64 i=lo;i<hi;++i) rank[order[i]]=static_cast<u32>(i);
    });
    Buffer<u8> buffer(width_*stride_);
    std::vector<i64> fill(static_cast<std::size_t>(pages_));
    original(s,[&](const Source& page,i64 first) {
      const i64 parts=std::min<i64>(threads,page.n);
      std::vector<i64> group(static_cast<std::size_t>(parts*pages_));
      Pool::instance().run(parts,threads,[&](i64 part,int) {
        i64* count=group.data()+part*pages_;
        for (i64 i=part*page.n/parts;i<(part+1)*page.n/parts;++i) ++count[rank[first+i]/width_];
      });
      std::vector<i64> start(static_cast<std::size_t>(pages_+1));
      i64 at=0;
      for (i64 b=0;b<pages_;++b) {
        start[b]=at;
        for (i64 j=0;j<parts;++j) {
          i64& v=group[j*pages_+b];
          const i64 count=v;
          v=at;
          at+=count;
        }
      }
      start[pages_]=at;
      Pool::instance().run(parts,threads,[&](i64 part,int) {
        i64* cursor=group.data()+part*pages_;
        for (i64 i=part*page.n/parts;i<(part+1)*page.n/parts;++i) {
          const i64 pos=rank[first+i], b=pos/width_, j=cursor[b]++;
          where_[pos]=static_cast<u32>(fill[b]+j-start[b]);
          std::memcpy(buffer.data()+j*stride_,static_cast<const u8*>(page.data)+i*stride_,stride_);
        }
      });
      for (i64 b=0;b<pages_;++b) {
        const i64 count=start[b+1]-start[b];
        transfer(true,(b*width_+fill[b])*stride_,buffer.data()+start[b]*stride_,count*stride_);
        fill[b]+=count;
      }
    });
    for (i64 b=0;b<pages_;++b) {
      if (fill[b]!=std::min(width_,n_-b*width_)) throw std::runtime_error("Incomplete canonical page.");
    }
  }

  // Rows in [first,last), in canonical order. The loader may be called from
  // several threads on portions of one numerical tile; pin that page until
  // the last reader is through with it, even for a tile crossing a boundary.
  void load(const Source& s, i64 first, i64 last, double* x) {
    while (first < last) {
      auto p=get(first);
      const i64 have=std::min(last-first,p->first+p->count-first);
      Source local=s;
      local.data=p->bytes.data(); local.n=have; local.index=where_.data()+first;
      load_rows(local,have,[](i64 i){return i;},x);
      first+=have; x+=have*s.d;
    }
  }

  // All atoms or a sorted subset of them. The first row of a run represents
  // that atom; no duplicate or landmark must shift a subsequent position.
  template <class Work>
  void atoms(const Source& s, const i64* starts, const u32* subset, i64 count, Work&& work) {
    auto row=[&](i64 i) {
      const i64 a=subset?static_cast<i64>(subset[i]):i;
      return starts?starts[a]:a;
    };
    std::vector<u32> index;
    for (i64 i=0;i<count;) {
      auto p=get(row(i));
      const i64 first=i;
      index.clear();
      while (i<count && row(i)<p->first+p->count) index.push_back(where_[row(i++)]);
      Source local=s;
      local.data=p->bytes.data(); local.n=i-first; local.index=index.data();
      work(local,first);
    }
  }

  void release() { std::lock_guard<std::mutex> lock(guard_); current_.reset(); }

 private:
  std::shared_ptr<Page> get(i64 pos) {
    std::lock_guard<std::mutex> lock(guard_);
    const i64 first=pos/width_*width_;
    if (!current_ || current_->first!=first) {
      current_.reset();
      auto p=std::make_shared<Page>(first,std::min(width_,n_-first),stride_);
      transfer(false,first*stride_,p->bytes.data(),p->count*stride_);
      current_=std::move(p);
    }
    return current_;
  }
  void transfer(bool write, i64 offset, u8* buffer, i64 bytes) const {
#if defined(__linux__)
    while (bytes>0) {
      const auto done=write?pwrite(file_,buffer,bytes,offset):pread(file_,buffer,bytes,offset);
      if (done<0 && errno==EINTR) continue;
      if (done<=0) throw std::runtime_error("Could not read or write the canonical row store.");
      bytes-=done; offset+=done; buffer+=done;
    }
#else
    (void)write; (void)offset; (void)buffer; (void)bytes;
    throw std::runtime_error("File windows are unavailable on this platform.");
#endif
  }
#if defined(__linux__)
  int file_;
#endif
  i64 n_,stride_,width_,pages_;
  Buffer<u32> where_;
  std::mutex guard_;
  std::shared_ptr<Page> current_;
};

}  // namespace fissure
