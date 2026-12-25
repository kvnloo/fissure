// Cached projections for an unchanging empirical measure. A projection sees
// the same binary64 coordinates, row addresses, means, and reduction tree
// as Loader::plain; only the order of additions to integer bins can change.
#pragma once
#include "gpu.hpp"

namespace fissure {

class Projection {
 public:
  // Each proposal holds a contiguous range of the packed matrix. No larger
  // aggregate needs its own copy. Only one staging page resides on the host.
  Projection(Gpu& gpu, const Source& source, const u32* order, const u32* rows, const i64* count, i64 n, i64 k, BlockPages* pages, int fine, int half,
             int threads)
      : gpu_(gpu), n_(n), d_(pages ? pages->columns() : source.d), fine_(fine), half_(half), stream_(gpu) {
    gpu_.attach();
    start_.push_back(0);
    for (i64 j = 0; j < k; ++j) start_.push_back(start_.back() + count[j]);
    if (start_.back() != n) throw std::invalid_argument("The proposal ranges do not cover the measure.");
    std::size_t left = 0, all = 0;
    Gpu::check(gpu_.memory(&left, &all));
    if (pages) storage_ = pages->storage();
    if (storage_) rows_ = storage_->view;
    const i64 words = 4 * 2 * half + 3 * d_ + 2 * k + (n + 255) / 256 + 2;
    if (static_cast<double>(left) < sizeof(double) * (static_cast<double>(n) * ((storage_ ? 0 : d_) + 2) + words) + kSend) throw std::bad_alloc();
    where_.reset(n_);
    for (i64 i = 0; i < n_; ++i) where_[rows[i]] = static_cast<u32>(i);
    if (!storage_) data_ = Remote(gpu_, bytes(n_ * d_), false);
    fixed_ = Remote(gpu_, bytes(n_), false);
    keys_ = Remote(gpu_, bytes(n_), false);
    // The second use of the histogram buffer (after reading it back) is as
    // a zero counter followed by one byte per bin.
    bins_ = Remote(gpu_, bytes(4 * 2 * half), true);
    cube_ = Remote(gpu_, bytes((n + 255) / 256 + 1), true);
    vectors_ = Remote(gpu_, bytes(3 * d_ + 2 * k), true);
    const i64 tile = std::max<i64>(1, std::min<i64>(n, kSend / bytes(d_)));
    page_ = Remote(gpu_, std::max<std::size_t>(bytes(tile * d_), kSend), true);
    if (storage_) return;
    for (i64 first = 0; first < n_; first += tile) {
      i64 have = std::min<i64>(n_ - first, tile);
      parallel_for(have, kBatch * 8, threads, [&](i64 lo, i64 hi, int) {
        if (pages) return pages->read(rows + first + lo, 0, hi - lo, page_.as<double>() + lo * d_);
        load_rows(
            source, hi - lo,
            [&](i64 t) {
              const u32 r = rows[first + lo + t];
              return order ? order[r] : r;
            },
            page_.as<double>() + lo * d_);
      });
      send(page_, bytes(have * d_));
      void* args[] = {&page_.at, &first, &have, &d_, &n_, &data_.at};
      gpu_.run(Gpu::kPackRows, stream_, static_cast<unsigned>((have + 31) / 32), static_cast<unsigned>((d_ + 31) / 32), 0, args);
      wait();
    }
  }

  // ids concatenates the left and right lists of original proposals.
  template <class Sums>
  void project(const i32* ids, int ranges, i64 a, i64 b, const double* v, const double* const* mean, const double* shift, double units, Sums* bins,
               double* out) {
    static_assert(sizeof(Sums) == 4 * sizeof(u64));
    gpu_.attach();
    std::copy_n(v, d_, vectors_.as<double>());
    for (int h = 0; h < 2; ++h) std::copy_n(mean[h], d_, vectors_.as<double>() + (h + 1) * d_);
    i64* list = vectors_.as<i64>() + 3 * d_;
    i64 at = 0;
    for (int j = 0; j < ranges; ++j) {
      const i64 start = start_[ids[j]];
      list[2 * j + 1] = start - at;
      list[2 * j] = at += start_[ids[j] + 1] - start;
    }
    if (at != a + b) throw std::invalid_argument("Mismatched rows in a projection.");
    send(vectors_, bytes(3 * d_ + 2 * ranges));
    std::memset(bins_.host, 0, bytes(4 * 2 * half_));
    send(bins_, bytes(4 * 2 * half_));
    auto address = vectors_.at + bytes(3 * d_);
    double left = shift[0], right = shift[1];
    const i64 first = (a + 255) / 256, pieces = first + (b + 255) / 256;
    void* args[] = {&data_.at,    &n_,      &d_,     &a,     &b,     &left,      &right,    &units,
                    &vectors_.at, &address, &ranges, &fine_, &half_, &fixed_.at, &bins_.at, &cube_.at, &rows_};
    gpu_.run(Gpu::kProjectLine, stream_, static_cast<unsigned>(pieces), 1, 0, args);
    receive(bins_, bytes(4 * 2 * half_));
    receive(cube_, bytes(pieces));
    wait();
    std::memcpy(bins, bins_.host, bytes(4 * 2 * half_));
    for (i64 i = 0; i < pieces; ++i) out[4 + (i >= first)] += cube_.as<double>()[i];
  }

  // Reuse the projection matrix for both partitions. Each pass has its
  // own mean and coordinates; only the row storage is common.
  template <class Blocks, class Metric>
  bool whitened(const Blocks& blocks, i64 k, const double* mean, const Metric& metric, double* second, double* fourth) {
    constexpr i64 piece = 256;
    const i64 shared = 32 * (d_ + std::max<i64>(d_, 24)) * sizeof(double);
    if (shared > gpu_.block_bytes()) return false;
    i64 pieces = 0;
    for (i64 j = 0; j < k; ++j) pieces += (blocks.start[j + 1] - blocks.start[j] + piece - 1) / piece;
    // Results are pairs of doubles; the packed input ends on a word.
    // Align the output for the device's 16-byte vector store.
    const i64 head = (metric.stored() + d_ * k + pieces + 1) / 2 * 2;
    if (bytes(head + 2 * pieces) > kSend) return false;
    gpu_.attach();
    // keys_ is also used for line projections. At this stage it holds
    // (block in physical order, physical row in canonical block order).
    Buffer<u32> map(2 * n_);
    for (i64 b = 0; b < k; ++b) {
      for (i64 j = blocks.start[b]; j < blocks.start[b + 1]; ++j) {
        const u32 at = where_[blocks.item[j]];
        map[2 * static_cast<i64>(at)] = static_cast<u32>(b);
        map[2 * j + 1] = at;
      }
    }
    for (i64 t = 0; t < n_; t += kSend / 8) {
      const i64 count = std::min(n_ - t, kSend / 8);
      std::copy_n(map.data() + 2 * t, 2 * count, page_.as<u32>());
      Gpu::check(gpu_.upload(keys_.at + bytes(t), page_.host, bytes(count), stream_));
      wait();
    }
    i32 d = static_cast<i32>(d_), r = 0;
    double root = 0.0;
    metric.write(page_.as<double>(), r, root);
    std::copy_n(mean, d_ * k, page_.as<double>() + metric.stored());
    u32* spans = page_.as<u32>() + 2 * (head - pieces);
    i64 q = 0;
    for (i64 j = 0; j < k; ++j) {
      for (i64 t = blocks.start[j]; t < blocks.start[j + 1]; t += piece, ++q) {
        spans[2 * q] = static_cast<u32>(t);
        spans[2 * q + 1] = static_cast<u32>(std::min(t + piece, blocks.start[j + 1]));
      }
    }
    send(page_, bytes(head));
    auto mu = page_.at + bytes(metric.stored()), range = page_.at + bytes(head - pieces), out = page_.at + bytes(head);
    void* first[] = {&data_.at, &n_, &keys_.at, &page_.at, &mu, &d, &r, &root, &fixed_.at, &rows_};
    gpu_.run(Gpu::kMetricRows, stream_, static_cast<unsigned>((n_ + 31) / 32), 1, static_cast<unsigned>(shared), first);
    void* last[] = {&fixed_.at, &keys_.at, &range, &pieces, &out};
    gpu_.run(Gpu::kMetricSums, stream_, static_cast<unsigned>((pieces + 255) / 256), 1, 0, last);
    Gpu::check(gpu_.download(page_.host, out, bytes(2 * pieces), stream_));
    wait();
    q = 0;
    const double* partial = page_.as<double>();
    for (i64 j = 0; j < k; ++j) {
      double s = 0.0, f = 0.0;
      for (i64 t = blocks.start[j]; t < blocks.start[j + 1]; t += piece, ++q) {
        s += partial[2 * q];
        f += partial[2 * q + 1];
      }
      if (blocks.start[j + 1] - blocks.start[j] <= 1) {
        second[j] = 0.0;
        fourth[j] = 0.0;
      } else {
        second[j] = s;
        fourth[j] = f;
      }
    }
    return true;
  }

  void fetch(i64 n, const u8* open, Buffer<u64>& key) {
    if (!key.size()) return;
    gpu_.attach();
    *bins_.as<u32>() = 0;
    std::copy_n(open, 2 * half_, bins_.as<u8>() + 4);
    send(bins_, 4 + 2 * half_);
    auto address = bins_.at + 4;
    void* args[] = {&fixed_.at, &n, &fine_, &half_, &address, &bins_.at, &keys_.at};
    gpu_.run(Gpu::kSelectLine, stream_, static_cast<unsigned>((n + 255) / 256), 1, 0, args);
    receive(bins_, 4);
    for (i64 i = 0; i < key.size(); i += kSend / 8) {
      const i64 count = std::min<i64>(key.size() - i, kSend / 8);
      Gpu::check(gpu_.download(page_.host, keys_.at + bytes(i), bytes(count), stream_));
      wait();
      std::copy_n(page_.as<u64>(), count, key.data() + i);
    }
    if (*bins_.as<u32>() != key.size()) throw std::runtime_error("The histogram and projection disagree.");
  }

 private:
  using Remote = detail::Remote;
  static constexpr i64 kSend = i64{1} << 24;
  static std::size_t bytes(i64 words) { return static_cast<std::size_t>(words) * sizeof(u64); }
  void send(Remote& buf, std::size_t count) { Gpu::check(gpu_.upload(buf.at, buf.host, count, stream_)); }
  void receive(Remote& buf, std::size_t count) { Gpu::check(gpu_.download(buf.host, buf.at, count, stream_)); }
  void wait() { Gpu::check(gpu_.wait(stream_)); }
  Gpu& gpu_;
  i64 n_, d_;
  int fine_, half_;
  detail::Queue stream_;
  Remote data_, fixed_, keys_, bins_, cube_, vectors_, page_;
  Buffer<u32> where_;
  std::shared_ptr<RawBlocks> storage_;
  RawRows rows_{};
  std::vector<i64> start_;
};

}  // namespace fissure
