// A canonical row stream over a read-only, contiguous file mapping. Pages
// and all file offsets are in input precision. The temporary backing file
// is private to the caller, which owns its descriptor and deletion.
#pragma once
#include "points.hpp"
#include "cover.hpp"
#include <cerrno>
#include <mutex>
#if defined(__linux__)
#include <unistd.h>
#endif

namespace fissure {

// A storage limit is recoverable by starting over without a backing store.
// Incomplete reads or arbitrary I/O errors must still fail the fit.
struct OutOfSpace {};

// Fit-local cache of leading physical pages. Keep at least half the free
// device memory for the arithmetic. When the source is rearranged, reuse
// each consumed page for its own sorted runs, so both forms together never
// cost more than a single set of pages. A suffix streams through the file.
class CachedRanges {
  using Remote = detail::Remote;
  struct Run {
    i64 offset, length;
  };

 public:
  CachedRanges(Gpu& gpu, i64 n, i64 stride, i64 width, i64 pages, i64 budget) : gpu_(gpu), stream_(gpu), stride_(stride), runs_(pages), skip_(pages) {
    std::size_t free, all;
    Gpu::check(gpu.memory(&free, &all));
    const i64 slots = static_cast<i64>(free) / (2 * budget);
    if (!slots) throw std::bad_alloc();
    limit = std::min(n, slots * width);
    table_ = Remote(gpu, limit * stride, false);
    window_ = Remote(gpu, width * stride, true);
  }

  // Each caller completes its operation before exposing the staging page.
  const void* read(const void* source, i64 first, i64 n) {
    gpu_.attach();
    const auto at = table_.at + first * stride_;
    if (first >= loaded_) {
      std::memcpy(window_.host, source, n * stride_);
      Gpu::check(gpu_.upload(at, window_.host, n * stride_, stream_));
      loaded_ = first + n;
    } else {
      Gpu::check(gpu_.download(window_.host, at, n * stride_, stream_));
    }
    Gpu::check(gpu_.wait(stream_));
    return window_.host;
  }
  void arrange(i64 first, i64 n, const u8* buffer, const std::vector<i64>& start) {
    gpu_.attach();
    for (std::size_t b = 0; b < runs_.size(); ++b) {
      const i64 count = start[b + 1] - start[b];
      if (count) runs_[b].push_back({first + start[b], count});
      skip_[b] += start[b + 1];
    }
    std::memcpy(window_.host, buffer, n * stride_);
    Gpu::check(gpu_.upload(table_.at + first * stride_, window_.host, n * stride_, stream_));
    Gpu::check(gpu_.wait(stream_));
  }
  using Lookup = std::vector<std::pair<i64, i64>>;
  i64 position(i64 b, i64 within) const {
    for (const auto& run : runs_[b]) {
      if (within < run.length) return run.offset + within;
      within -= run.length;
    }
    return -1;
  }
  void fetch(const Lookup& row, u8* out, i64 width) {
    gpu_.attach();
    const i64 size = static_cast<i64>(row.size());
    for (i64 i = 0; i < size; i += width) {
      const i64 n = std::min(width, size - i);
      auto* page = window_.as<u8>();
      for (i64 t = 0; t < n; ++t) {
        Gpu::check(gpu_.download(page + t * stride_, table_.at + row[i + t].first * stride_, stride_, stream_));
      }
      Gpu::check(gpu_.wait(stream_));
      for (i64 t = 0; t < n; ++t) std::memcpy(out + row[i + t].second * stride_, page + t * stride_, stride_);
    }
  }
  i64 skip(i64 b) const { return skip_[b]; }
  i64 gather(i64 b, u8* data) {
    gpu_.attach();
    i64 count = 0;
    for (auto run : runs_[b]) {
      Gpu::check(gpu_.download(window_.as<u8>() + count * stride_, table_.at + run.offset * stride_, run.length * stride_, stream_));
      count += run.length;
    }
    Gpu::check(gpu_.wait(stream_));
    std::memcpy(data, window_.host, count * stride_);
    return count;
  }
  Remote take() { return std::move(table_); }
  i64 limit;
  bool done = false;

 private:
  Gpu& gpu_;
  detail::Queue stream_;
  i64 stride_, loaded_ = 0;
  Remote table_, window_;
  std::vector<std::vector<Run>> runs_;
  std::vector<i64> skip_;
};

class RawBlocks;

class RowPages {
  struct Page {
    i64 first, count;
    Buffer<u8> bytes;
    Page(i64 start, i64 n, i64 stride) : first(start), count(n), bytes(n * stride) {}
  };

 public:
  std::shared_ptr<RawBlocks> share(const Source&, const u32*, u32*, int);
  Buffer<double> gram;
  static constexpr i64 kBytes = i64{1} << 28;  // one 256 MiB I/O buffer
  RowPages(const Source& s, int file) : file_(file), n_(s.n), stride_(s.row_stride) {
    if (s.ptr || s.index || s.columns || s.table || !s.n || !s.d || s.row_stride != s.d * s.col_stride || (s.dtype != kF32 && s.dtype != kF64) ||
        s.col_stride != (s.dtype == kF32 ? 4 : 8))
      throw std::invalid_argument("Expected a dense file mapping.");
    width_ = std::min(n_, std::max<i64>(1, kBytes / stride_));
    pages_ = (n_ + width_ - 1) / width_;
    if (file >= 0 && s.device && pages_ > 1 && stride_ <= kBytes) {
      if (Gpu* gpu = Gpu::get()) {
        try {
          cache_ = std::make_unique<CachedRanges>(*gpu, n_, stride_, width_, pages_, kBytes);
        } catch (const std::bad_alloc&) {
        }  // Use the ordinary file.
      }
    }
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
    const int error = madvise(reinterpret_cast<void*>(at - skip), static_cast<std::size_t>(bytes) + skip, MADV_DONTNEED);
    if (error) throw std::runtime_error("Could not release a read-only input window.");
#else
    (void)data;
    (void)bytes;
    throw std::runtime_error("File windows are unavailable on this platform.");
#endif
  }

  // Visit the original file in increasing order. The row with local index i
  // has global index first+i. An early failure also releases a mapped page.
  template <class Work>
  void original(const Source& s, Work&& work) const {
    for (i64 first = 0; first < n_; first += width_) {
      Source part = s;
      part.data = static_cast<const u8*>(s.data) + first * stride_;
      part.n = std::min(width_, n_ - first);
      const void* address = part.data;
      const bool use = cache_ && !cache_->done && first < cache_->limit;
      try {
        if (use) part.data = cache_->read(address, first, part.n);
        work(part, first);
      } catch (...) {
        retire(address, part.n * stride_);
        throw;
      }
      retire(address, part.n * stride_);
    }
  }

  // Many scattered reference visits would pin nearly the whole mapping
  // under a large read-ahead window. Gather once in physical order, then
  // address an immutable copy of just the selected rows in input precision.
  Source references(const Source& s, const u32* ids, i64 count, Buffer<u8>& bytes) const {
    std::vector<std::pair<u32, u32>> at(static_cast<std::size_t>(count));
    for (i64 j = 0; j < count; ++j) at[j] = {ids[j], static_cast<u32>(j)};
    std::sort(at.begin(), at.end());
    bytes.reset(count * stride_);
    i64 j = 0;
    original(s, [&](const Source& page, i64 first) {
      while (j < count && at[j].first < first + page.n) {
        std::memcpy(bytes.data() + at[j].second * stride_, static_cast<const u8*>(page.data) + (at[j].first - first) * stride_, stride_);
        ++j;
      }
    });
    Source ref = s;
    ref.n = count;
    ref.data = bytes.data();
    return ref;
  }

  // The requested rows are already in canonical storage. Gather their
  // unmodified bytes in destination order without faulting the original
  // mapping again. The cumulative prefix through page b was omitted on disk.
  Source selected(const Source& s, const i64* starts, const i64* atoms, i64 count, Buffer<u8>& bytes, int threads) {
    bytes.reset(count * stride_);
    CachedRanges::Lookup memory, disk;
    for (i64 i = 0; i < count; ++i) {
      const i64 row = starts ? starts[atoms[i]] : atoms[i];
      const i64 b = row / width_, j = where_[row];
      const i64 at = cache_ ? cache_->position(b, j) : -1;
      if (at >= 0) memory.emplace_back(at, i);
      else disk.emplace_back(b * width_ + j - (cache_ ? cache_->skip(b) : 0), i);
    }
    std::sort(disk.begin(), disk.end());
    const auto size = static_cast<i64>(disk.size());
    const i64 parts = std::min<i64>(threads, size);
    Pool::instance().run(parts + !memory.empty(), threads, [&](i64 p, int) {
      if (p == parts) {
        cache_->fetch(memory, bytes.data(), width_);
        return;
      }
      for (i64 j = p * size / parts; j < (p + 1) * size / parts; ++j) {
        const auto [offset, ordinal] = disk[j];
        transfer(false, offset * stride_, bytes.data() + ordinal * stride_, stride_);
      }
    });
    Source ref = s;
    ref.n = count;
    ref.data = bytes.data();
    return ref;
  }

  // Equal radii are broken lexicographically in the normalized columns, then
  // by original row. Materializing every tied row can take the whole table;
  // instead sort on as many successive columns as a window permits. After a
  // pass, repeated[i] records equality of all columns considered so far.
  void break_ties(const Source& s, u32* order, u8* repeated, int threads) {
    Buffer<u32> slot;
    i64 col = 0;
    while (col < s.d) {
      i64 ties = 0;
      for (i64 i = 0; i < n_; ++i) ties += (repeated[i] || (i + 1 < n_ && repeated[i + 1]));
      if (!ties) return;
      slot.reset(n_);
      i64 at = 0;
      for (i64 i = 0; i < n_; ++i)
        if (repeated[i] || (i + 1 < n_ && repeated[i + 1])) slot[order[i]] = static_cast<u32>(++at);
      const i64 width = std::min(s.d - col, std::max<i64>(1, kBytes / (ties * 8)));
      Buffer<double> key(ties * width);
      original(s, [&](const Source& page, i64 start) {
        parallel_for(page.n, std::max<i64>(1, 65536 / s.d), threads, [&](i64 a, i64 b, int) {
          std::vector<double> x(static_cast<std::size_t>(s.d));
          for (i64 j = a; j < b; ++j) {
            const i64 t = slot[start + j];
            if (!t) continue;
            load_normalized(page, j, x.data());
            std::copy_n(x.data() + col, width, key.data() + (t - 1) * width);
          }
        });
      });
      auto compare = [&](u32 i, u32 j) {
        const double* x = key.data() + (static_cast<i64>(slot[i]) - 1) * width;
        const double* y = key.data() + (static_cast<i64>(slot[j]) - 1) * width;
        for (i64 c = 0; c < width; ++c)
          if (x[c] != y[c]) return x[c] < y[c] ? -1 : 1;
        return 0;
      };
      for (i64 i = 0; i < n_;) {
        i64 j = i + 1;
        while (j < n_ && repeated[j]) ++j;
        if (j > i + 1) {
          std::sort(order + i, order + j, [&](u32 a, u32 b) {
            const int c = compare(a, b);
            return c < 0 || (!c && a < b);
          });
          for (i64 t = i + 1; t < j; ++t) repeated[t] = compare(order[t - 1], order[t]) == 0;
        }
        i = j;
      }
      col += width;
    }
  }

  // Counting-sort the file into page-sized consecutive ranges of canonical
  // positions. Within each range a small index supplies the exact row order;
  // this avoids a second full-file copy and all random writes to the disk.
  void arrange(const Source& s, const u32* order, int threads) {
    where_.reset(n_);
    Buffer<u32> rank(n_);
    parallel_for(n_, 1 << 16, threads, [&](i64 lo, i64 hi, int) {
      for (i64 i = lo; i < hi; ++i) rank[order[i]] = static_cast<u32>(i);
    });
    Buffer<u8> buffer(width_ * stride_);
    std::vector<i64> fill(static_cast<std::size_t>(pages_));
    original(s, [&](const Source& page, i64 first) {
      const i64 parts = std::min<i64>(threads, page.n);
      std::vector<i64> group(static_cast<std::size_t>(parts * pages_));
      Pool::instance().run(parts, threads, [&](i64 part, int) {
        i64* count = group.data() + part * pages_;
        for (i64 i = part * page.n / parts; i < (part + 1) * page.n / parts; ++i) ++count[rank[first + i] / width_];
      });
      std::vector<i64> start(static_cast<std::size_t>(pages_ + 1));
      i64 at = 0;
      for (i64 b = 0; b < pages_; ++b) {
        start[b] = at;
        for (i64 j = 0; j < parts; ++j) {
          i64& v = group[j * pages_ + b];
          const i64 count = v;
          v = at;
          at += count;
        }
      }
      start[pages_] = at;
      Pool::instance().run(parts, threads, [&](i64 part, int) {
        i64* cursor = group.data() + part * pages_;
        for (i64 i = part * page.n / parts; i < (part + 1) * page.n / parts; ++i) {
          const i64 pos = rank[first + i], b = pos / width_, j = cursor[b]++;
          where_[pos] = static_cast<u32>(fill[b] + j - start[b]);
          std::memcpy(buffer.data() + j * stride_, static_cast<const u8*>(page.data) + i * stride_, stride_);
        }
      });
      const bool resident = cache_ && first < cache_->limit;
      if (resident) cache_->arrange(first, page.n, buffer.data(), start);
      for (i64 b = 0; b < pages_; ++b) {
        const i64 count = start[b + 1] - start[b];
        if (!resident) {
          const i64 offset = b * width_ + fill[b] - (cache_ ? cache_->skip(b) : 0);
          transfer(true, offset * stride_, buffer.data() + start[b] * stride_, count * stride_);
        }
        fill[b] += count;
      }
    });
    if (cache_) cache_->done = true;
    for (i64 b = 0; b < pages_; ++b) {
      if (fill[b] != std::min(width_, n_ - b * width_)) throw std::runtime_error("Incomplete canonical page.");
    }
  }

  // Rows in [first,last), in canonical order. The loader may be called from
  // several threads on portions of one numerical tile; pin that page until
  // the last reader is through with it, even for a tile crossing a boundary.
  void load(const Source& s, i64 first, i64 last, double* x) {
    while (first < last) {
      auto p = get(first);
      const i64 have = std::min(last - first, p->first + p->count - first);
      Source local = s;
      local.data = p->bytes.data();
      local.n = have;
      local.index = where_.data() + first;
      load_rows(
          local, have, [](i64 i) { return i; }, x);
      first += have;
      x += have * s.d;
    }
  }

  // All atoms or a sorted subset of them. The first row of a run represents
  // that atom; no duplicate or landmark must shift a subsequent position.
  template <class Work>
  void atoms(const Source& s, const i64* starts, const u32* subset, i64 count, int threads, Work&& work) {
    auto row = [&](i64 i) {
      const i64 a = subset ? static_cast<i64>(subset[i]) : i;
      return starts ? starts[a] : a;
    };
    std::vector<u32> index;
    for (i64 i = 0; i < count;) {
      auto p = get(row(i));
      const i64 first = i;
      index.clear();
      while (i < count && row(i) < p->first + p->count) index.push_back(where_[row(i++)]);
      Source local = s;
      local.data = p->bytes.data();
      local.n = i - first;
      local.index = index.data();
      // Keep p while the next page and only that page is read. The team
      // rejoins here, before visiting any later atom or reusing its index.
      Pool::instance().run(i < count ? 2 : 1, threads, [&](i64 task, int) {
        if (task) get(row(i));
        else {
          work(local, first);
        }
      });
    }
  }

  void release() {
    std::lock_guard<std::mutex> lock(guard_);
    current_.reset();
  }

 private:
  std::shared_ptr<Page> get(i64 pos) {
    std::lock_guard<std::mutex> lock(guard_);
    const i64 first = pos / width_ * width_;
    if (!current_ || current_->first != first) {
      current_.reset();
      auto p = std::make_shared<Page>(first, std::min(width_, n_ - first), stride_);
      const i64 b = first / width_;
      const i64 prefix = cache_ ? cache_->gather(b, p->bytes.data()) : 0;
      const i64 offset = first + prefix - (cache_ ? cache_->skip(b) : 0);
      transfer(false, offset * stride_, p->bytes.data() + prefix * stride_, (p->count - prefix) * stride_);
      current_ = std::move(p);
    }
    return current_;
  }
  void transfer(bool write, i64 offset, u8* buffer, i64 bytes) const { transfer(file_, write, offset, buffer, bytes); }

 public:
  static void transfer(int file_, bool write, i64 offset, u8* buffer, i64 bytes) {
#if defined(__linux__)
    while (bytes > 0) {
      const auto done = write ? pwrite(file_, buffer, bytes, offset) : pread(file_, buffer, bytes, offset);
      if (done < 0 && errno == EINTR) continue;
      if (done < 0 && write && (errno == ENOSPC || errno == EDQUOT || errno == EFBIG)) throw OutOfSpace{};
      if (done <= 0) throw std::runtime_error("Could not read or write the canonical row store.");
      bytes -= done;
      offset += done;
      buffer += done;
    }
#else
    (void)file_;
    (void)write;
    (void)offset;
    (void)buffer;
    (void)bytes;
    throw std::runtime_error("File windows are unavailable on this platform.");
#endif
  }

 private:
  int file_;
  i64 n_, stride_, width_, pages_;
  Buffer<u32> where_;
  std::unique_ptr<CachedRanges> cache_;
  std::mutex guard_;
  std::shared_ptr<Page> current_;
};

// Physical rows in their original precision. A logical row of a proposal
// is an index into the concatenation of the retained runs and their file
// complement. The device sees the same descriptor by value.
struct RawRows {
  detail::Driver::Address first, last, index, gauge;
  i64 split;
  double unit;
  i64 bytes;
};
static_assert(sizeof(RawRows) == 7 * sizeof(i64));

class RawBlocks {
  using Remote = detail::Remote;

 public:
  // The CPU tile, staging allocation and permutation are shared by all
  // readers. Tiling only changes addresses; it never divides a reduction.
  static constexpr i64 kWindow = std::min<i64>(RowPages::kBytes, i64{1} << 24);
  RawBlocks(Gpu& gpu, CachedRanges& cache, int file, const Source& s, i64 width, const u32* where, const u32* item,
            u32* position, int threads)
      : gpu_(gpu), stream_(gpu), d_(s.d) {
    const i64 n = s.n;
    const i64 stride = s.row_stride;
    if (n > cache.limit) suffix_ = Remote(gpu_, (n - cache.limit) * stride, false);
    index_ = Remote(gpu_, n * sizeof(u32), false);
    gauge_ = Remote(gpu_, 2 * d_ * sizeof(double), false);
    page_ = Remote(gpu_, std::max(kWindow, 2 * d_ * static_cast<i64>(sizeof(double))), true);
    std::copy_n(s.origin, d_, page_.as<double>());
    std::copy_n(s.mean, d_, page_.as<double>() + d_);
    send(gauge_.at, 2 * d_ * sizeof(double));
    const i64 total = (n - cache.limit) * stride;
    for (i64 at = 0; at < total; at += kWindow) {
      const i64 bytes = std::min(kWindow, total - at);
      RowPages::transfer(file, false, at, page_.as<u8>(), bytes);
      send(suffix_.at + at, bytes);
    }
    const i64 step = kWindow / sizeof(u32);
    for (i64 at = 0; at < n; at += step) {
      const i64 count = std::min(step, n - at);
      auto* order = page_.as<u32>();
      parallel_for(count, 4096, threads, [&](i64 lo, i64 hi, int) {
        for (i64 i = lo; i < hi; ++i) {
          const u32 row = item[at + i];
          const i64 b = row / width, offset = where[row];
          const i64 q = cache.position(b, offset);
          const i64 key = q >= 0 ? q : cache.limit + b * width + offset - cache.skip(b);
          if (key < 0 || key >= n) throw std::runtime_error("Incomplete proposal row index.");
          position[row] = static_cast<u32>(at + i);
          order[i] = static_cast<u32>(key);
        }
      });
      send(index_.at + at * sizeof(u32), count * sizeof(u32));
    }
    // Only now may ownership leave the original store. In particular an
    // allocation failure above can still use its ordinary file-backed path.
    prefix_ = cache.take();
    view = {prefix_.at, suffix_.at, index_.at, gauge_.at, cache.limit, s.unit, s.col_stride};
  }
  void read(i64 first, i64 count, double* out) {
    std::lock_guard<std::mutex> lock(staging_);
    gpu_.attach();
    void* args[] = {&view, &first, &count, &d_, &page_.at};
    gpu_.run(Gpu::kBlockPage, stream_, static_cast<unsigned>((count + 7) / 8), 1, 0, args);
    const auto bytes = count * d_ * sizeof(double);
    Gpu::check(gpu_.download(page_.host, page_.at, bytes, stream_));
    Gpu::check(gpu_.wait(stream_));
    std::memcpy(out, page_.host, bytes);
  }

  static constexpr i64 kMoment = 1024, kForm = 256;

  // Reductions read the raw table directly. Stage only the descriptors,
  // the vectors of their per-piece sums, and the requested scatter output.
  bool reduce(const i64* start, i64 k, double* mean, double* radial, double* trace, double* const* scatter) {
    using Address = detail::Driver::Address;
    struct Range {
      i64 begin, end, first, pieces, matrix;
    };
    struct Piece {
      i64 begin, end, block;
    };
    struct Tables {
      Address ranges, pieces, part, out, scatter;
    };
    const i64 d = d_, stride = 2 * d + 1;
    const i64 shared = 8 * 32 * (d | 1);
    // One lane per column plus one warp of radii in shared memory.
    if (!k || d > 256 || shared + 32 * 8 > gpu_.block_bytes()) return false;
    std::lock_guard<std::mutex> lock(staging_);
    gpu_.attach();
    i64 np = 0, ns = 0;
    for (i64 b = 0; b < k; ++b) {
      if (start[b] >= start[b + 1]) return false;
      np += (start[b + 1] - start[b] + kMoment - 1) / kMoment;
      ns += scatter[b] != nullptr;
    }
    const i64 side = (d + 15) / 16;
    const i64 limit = std::numeric_limits<i32>::max();
    if (k > limit / (side * side) || np > limit) return false;
    Buffer<Range> groups;
    Buffer<Piece> pieces;
    Remote storage;
    const i64 bytes = k * sizeof(Range) + np * sizeof(Piece) + 8 * (stride * (k + np) + ns * d * d);
    try {
      groups.reset(k);
      pieces.reset(np);
      storage = Remote(gpu_, bytes, false);
    } catch (const std::bad_alloc&) {
      return false;
    }
    i64 p = 0, m = 0;
    for (i64 b = 0; b < k; ++b) {
      const i64 first = p;
      for (i64 i = start[b]; i < start[b + 1]; i += kMoment) pieces[p++] = {i, std::min(start[b + 1], i + kMoment), b};
      groups[b] = {start[b], start[b + 1], first, p - first, scatter[b] ? m++ : -1};
    }
    Tables a{};
    a.ranges = storage.at;
    a.pieces = a.ranges + k * sizeof(Range);
    a.part = a.pieces + np * sizeof(Piece);
    a.out = a.part + np * stride * 8;
    a.scatter = a.out + k * stride * 8;
    upload(a.ranges, groups.data(), k * sizeof(Range));
    upload(a.pieces, pieces.data(), np * sizeof(Piece));
    void* first[] = {&view, &a, &d_};
    void* last[] = {&a, &d_};
    gpu_.run(Gpu::kPieceMean, stream_, static_cast<unsigned>(np), 1, 0, first);
    gpu_.run(Gpu::kBlockMean, stream_, static_cast<unsigned>(k), 1, 0, last);
    gpu_.run(Gpu::kPieceMoments, stream_, static_cast<unsigned>(np), 1, static_cast<unsigned>(shared), first);
    gpu_.run(Gpu::kBlockMoments, stream_, static_cast<unsigned>(k), 1, 0, last);
    if (ns) gpu_.run(Gpu::kBlockScatter, stream_, static_cast<unsigned>(k * side * side), 1, 0, first);
    for (i64 b = 0; b < k; ++b) {
      receive(a.out + b * stride * 8, stride * 8);
      const auto* result = page_.as<double>();
      std::copy_n(result, d, mean + b * d);
      std::copy_n(result + d, d, radial + b * d);
      trace[b] = result[2 * d];
      if (scatter[b]) {
        for (i64 lo = 0; lo < d * d; lo += kWindow / 8) {
          const i64 n = std::min(kWindow / 8, d * d - lo);
          receive(a.scatter + (groups[b].matrix * d * d + lo) * 8, n * 8);
          std::copy_n(page_.as<double>(), n, scatter[b] + lo);
        }
      }
    }
    return true;
  }

  // The row list need not be contiguous: a module can comprise proposals
  // in any order. Windows contain only whole, consecutive pieces.
  bool forms(const u32* position, const u32* item, i64 n, const double* mean, const double* v, i64 q, double* out) {
    const i64 shared = d_ * 33 * 8;
    const i64 chunk = kForm;
    const i64 fixed = (q + 1) * d_ * 8, piece = chunk * sizeof(u32) + q * 8;
    if (!n || q <= 0 || q > 8 * 65535 || shared > gpu_.block_bytes() || fixed + piece > kWindow) return false;
    std::lock_guard<std::mutex> lock(staging_);
    gpu_.attach();
    const i64 batch = (kWindow - fixed) / piece;
    auto positions = page_.at + fixed;
    auto partial = positions + batch * chunk * sizeof(u32);
    std::copy_n(mean, d_, page_.as<double>());
    std::copy_n(v, q * d_, page_.as<double>() + d_);
    send(page_.at, fixed);
    std::fill_n(out, q, 0.0);
    for (i64 first = 0; first < n; first += batch * chunk) {
      i64 count = std::min(n - first, batch * chunk), width = chunk;
      const i64 parts = (count + chunk - 1) / chunk;
      auto* index = page_.as<u32>();
      for (i64 i = 0; i < count; ++i) index[i] = position[item[first + i]];
      send(positions, count * sizeof(u32));
      void* args[] = {&view, &d_, &page_.at, &q, &positions, &count, &width, &partial};
      gpu_.run(Gpu::kPieceForms, stream_, static_cast<unsigned>(parts), static_cast<unsigned>((q + 7) / 8), static_cast<unsigned>(shared), args);
      receive(partial, parts * q * 8);
      const auto* value = page_.as<double>();
      for (i64 p = 0; p < parts; ++p) {
        for (i64 j = 0; j < q; ++j) out[j] += value[p * q + j];
      }
    }
    return true;
  }
  RawRows view{};

 private:
  std::mutex staging_;
  void upload(detail::Driver::Address to, const void* data, i64 count) {
    for (i64 i = 0; i < count; i += kWindow) {
      const i64 bytes = std::min(kWindow, count - i);
      std::memcpy(page_.host, static_cast<const u8*>(data) + i, bytes);
      send(to + i, bytes);
    }
  }
  void receive(detail::Driver::Address from, i64 bytes) {
    Gpu::check(gpu_.download(page_.host, from, bytes, stream_));
    Gpu::check(gpu_.wait(stream_));
  }
  void send(detail::Driver::Address to, i64 bytes) {
    Gpu::check(gpu_.upload(to, page_.host, bytes, stream_));
    Gpu::check(gpu_.wait(stream_));
  }
  Gpu& gpu_;
  detail::Queue stream_;
  i64 d_;
  Remote prefix_, suffix_, index_, gauge_, page_;
};

inline std::shared_ptr<RawBlocks> RowPages::share(const Source& s, const u32* item, u32* position, int threads) {
  if (s.columns || !cache_ || !cache_->done || s.d * s.col_stride != stride_) return {};
  Gpu* gpu = Gpu::get();
  if (!gpu) return {};
  try {
    return std::make_shared<RawBlocks>(*gpu, *cache_, file_, s, width_, where_.data(), item, position, threads);
  } catch (const std::bad_alloc&) {
    return {};
  }
}

// A second ordering, by original proposal then canonical row. A merged block
// traverses just a concatenation of these ranges. Modules can instead read
// interleaved ranges; none of their reductions depends on the cache order.
class BlockPages {
  struct Tile {
    i64 first, count;
    Buffer<double> rows;
    Tile(i64 base, i64 size, i64 d) : first(base), count(size), rows(size * d) {}
  };

 public:
  BlockPages(int file, RowPages* source, bool table) : input(source), projected(table), file_(file) {}
  RowPages* input;
  const bool projected;
  i64 columns() const { return d_; }
  bool forms(const u32* item, i64 n, const double* mean, const double* v, i64 q, double* out) {
    return remote_ && remote_->forms(position_.data(), item, n, mean, v, q, out);
  }
  RawRows raw() const { return remote_ ? remote_->view : RawRows{}; }
  const std::shared_ptr<RawBlocks>& storage() const { return remote_; }

  // `item` gives canonical positions, increasing in each original proposal.
  // Stream the canonical source once, appending each run to its final range.
  template <class Fill>
  void assign(const Source& source, i64 n, i64 d, const u32* item, const i64* start, i64 groups, int threads, Fill&& fill) {
    n_ = n;
    d_ = d;
    position_.reset(n);
    if (!projected) remote_ = input->share(source, item, position_.data(), threads);
    if (remote_) {
      input = nullptr;
      reserve(RawBlocks::kWindow / (8 * d));
      return;
    }
    const i64 width = std::min(n, std::max<i64>(1, RowPages::kBytes / (16 * d)));
    Buffer<double> data(width * d), ordered(width * d);
    std::vector<i64> at(start, start + groups), offset(groups + 1);
    for (i64 first = 0; first < n; first += width) {
      const i64 count = std::min(width, n - first);
      fill(first, count, data.data());
      for (i64 b = 0; b < groups; ++b) {
        const u32* p = item + at[b];
        const u32* end = std::lower_bound(p, item + start[b + 1], static_cast<u32>(first + count));
        offset[b + 1] = offset[b] + (end - p);
      }
      if (offset[groups] != count) throw std::runtime_error("Unordered member rows.");
      parallel_for(groups, 1, threads, [&](i64 a, i64 b, int) {
        for (i64 q = a; q < b; ++q) {
          const i64 have = offset[q + 1] - offset[q];
          auto* to = ordered.data() + offset[q] * d;
          for (i64 t = 0; t < have; ++t) {
            const i64 i = item[at[q] + t];
            position_[i] = static_cast<u32>(at[q] + t);
            std::memcpy(to + t * d, data.data() + (i - first) * d, 8 * d);
          }
          RowPages::transfer(file_, true, at[q] * d * 8, reinterpret_cast<u8*>(to), have * d * 8);
          at[q] += have;
        }
      });
    }
    input = nullptr;
    // One block-moment piece per tile; the cache occupies at most one
    // canonical I/O window, apart from the active tile of each reader.
    reserve(std::min<i64>(1024, RowPages::kBytes / (8 * d)));
  }

  void reserve(i64 maximum) {
    const i64 d = d_, n = n_;
    rows_ = std::max<i64>(1, maximum);
    cached_.resize((n + rows_ - 1) / rows_);
    fifo_.resize(std::min<i64>(cached_.size(), std::max<i64>(1, RowPages::kBytes / (8 * d * rows_))), -1);
  }

  void read(const u32* position, i64 first, i64 count, double* out) {
    std::shared_ptr<Tile> tile;
    for (i64 i = 0; i < count; ++i) {
      const i64 row = position_[position ? position[i] : first + i];
      if (!tile || row < tile->first || row >= tile->first + tile->count) tile = get(row / rows_);
      std::memcpy(out + i * d_, tile->rows.data() + (row - tile->first) * d_, 8 * d_);
    }
  }

 private:
  std::shared_ptr<Tile> get(i64 b) {
    std::lock_guard<std::mutex> lock(turn_);
    if (!cached_[b]) {
      auto& retired = fifo_[next_];
      if (retired >= 0) cached_[retired].reset();
      const i64 first = b * rows_;
      auto p = std::make_shared<Tile>(first, std::min(rows_, n_ - first), d_);
      if (remote_) remote_->read(first, p->count, p->rows.data());
      else RowPages::transfer(file_, false, first * d_ * 8, reinterpret_cast<u8*>(p->rows.data()), p->count * d_ * 8);
      cached_[b] = std::move(p);
      retired = b;
      next_ = (next_ + 1) % fifo_.size();
    }
    return cached_[b];
  }
  int file_;
  i64 n_ = 0, d_ = 0, rows_ = 0;
  std::size_t next_ = 0;
  Buffer<u32> position_;
  std::vector<std::shared_ptr<Tile>> cached_;
  std::vector<i64> fifo_;
  std::mutex turn_;
  std::shared_ptr<RawBlocks> remote_;
};

}  // namespace fissure
