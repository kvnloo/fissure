// The graph stays on the device across solves. Just the two sides, their
// order and their initial vectors change. As on the host, every search has
// its own convergence test; a batch is only a queue of prospective steps.
#pragma once
#include "gpu.hpp"

namespace fissure {

class DeviceSystem {
  using Remote = detail::Remote;
  using Address = detail::Driver::Address;
  static constexpr int kRows = 256, kPieces = 256, kSegments = 512;
  // This is also the argument to the five kernels in the heat namespace.
  struct Equation {
    i32 rows, parts, sections, split;
    Address ptr, col, energy, range, begin, coarse;
    Address root, inverse, column, p, r, wide, x, s, sum, step;
  };

 public:
  template <class Graph>
  DeviceSystem(Gpu& gpu, const Graph& graph) : gpu_(gpu), size_(graph.n), stream_(gpu), slice_q_(gpu) {
    const std::size_t edges = static_cast<std::size_t>(graph.ptr[size_]);
    const std::size_t workspace = 8 * (8 * size_ + 16 + 2 * kPieces + 1 + kPieces * kPieces + 5 * kSegments);
    workspace_ = workspace;
    area_ = Remote(gpu_, workspace, true);
    ptr_ = upload(graph.ptr.data(), 8 * (size_ + 1), workspace);
    col_ = upload(graph.col.data(), 2 * edges, workspace);
    energy_ = upload(graph.energy.data(), 8 * edges, workspace);
    // Each of a proposal's dot products is independent. Group the rows by
    // length within that proposal; write the results back in canonical order.
    std::vector<u16> order(size_);
    std::iota(order.begin(), order.end(), u16{});
    const auto* ptr = graph.ptr.data();
    const auto degree = [ptr](u16 i) { return ptr[i + 1] - ptr[i]; };
    for (i64 p = 0; p < graph.k; ++p) {
      std::sort(order.begin() + graph.start[p], order.begin() + graph.start[p + 1], [&](u16 a, u16 b) { return degree(a) > degree(b); });
    }
    order_ = upload(order.data(), 2 * size_, workspace);
    wave_.order = order_.at;
  }

  // The correction workgroup handles a piece per thread; every segment
  // except the last of a piece is full. Wider systems stay on the host.
  bool fits(i64 pieces, i64 segments, i64 contacts) const { return pieces <= kPieces && segments <= kSegments && contacts > 0; }

  template <class Segments>
  double solve(i64 rows, i64 parts, const Segments& spans, double scale, double tolerance, std::array<double, 2> base, std::array<double, 2> heat,
               double rho, const std::vector<double>& coarse, const double* root, const double* inverse, const double* column, const double* p,
               const double* r, const double* wide, double* x) {
    std::lock_guard<std::mutex> guard(turn_);
    gpu_.attach();
    wave_.equation[0] = encode(0, rows, parts, spans, scale, tolerance, base, heat, rho, coarse, root, inverse, column, p, r, wide);
    fire(1);
    return result(0, x);
  }
  template <class Segments>
  Equation encode(int index, i64 rows, i64 parts, const Segments& spans, double scale, double tolerance, std::array<double, 2> base,
                  std::array<double, 2> heat, double rho, const std::vector<double>& coarse, const double* root, const double* inverse,
                  const double* column, const double* p, const double* r, const double* wide) {
    Remote& space = index ? rest_[index - 1] : area_;
    const i64 sections = static_cast<i64>(spans.size());
    Equation solve{};
    solve.rows = static_cast<i32>(rows);
    solve.parts = static_cast<i32>(parts);
    solve.sections = static_cast<i32>(sections);
    solve.ptr = ptr_.at;
    solve.col = col_.at;
    solve.energy = energy_.at;
    auto* storage = space.as<double>();
    std::size_t top = 0;
    auto next = [&](Address& slot, i64 words) {
      double* data = storage + top;
      slot = space.at + top * 8;
      top += static_cast<std::size_t>(words);
      return data;
    };
    auto* range = reinterpret_cast<i32*>(next(solve.range, 2 * sections));
    auto* begin = reinterpret_cast<i32*>(next(solve.begin, (parts + 2) / 2));
    for (i32 j = 0; j < solve.sections; ++j) {
      const auto& e = spans[j];
      if (e.hi - e.lo > kRows) throw std::invalid_argument("The diffusion segment is too long.");
      range[4 * j] = static_cast<i32>(e.lo);
      range[4 * j + 1] = static_cast<i32>(e.hi);
      range[4 * j + 2] = static_cast<i32>(e.base);
      range[4 * j + 3] = 2 * e.piece + e.side;
      if (!e.side) ++solve.split;
      if (!j || e.piece != spans[j - 1].piece) begin[e.piece] = j;
    }
    begin[parts] = solve.sections;
    double* matrix = next(solve.coarse, parts * parts);
    if (coarse.empty()) std::fill_n(matrix, parts * parts, 0.0);
    else
      for (i64 i = 0; i < parts; ++i) {
        for (i64 j = 0; j < parts; ++j) matrix[j * parts + i] = coarse[i * parts + j];
      }
    double* state = next(solve.step, 16 + parts);
    const double initial[] = {0.0, 0.0, scale, tolerance, base[0], base[1], heat[0], heat[1], rho};
    std::copy_n(initial, 9, state);
    std::copy_n(root, rows, next(solve.root, rows));
    std::copy_n(inverse, rows, next(solve.inverse, rows));
    std::copy_n(column, rows, next(solve.column, rows));
    std::copy_n(p, rows, next(solve.p, rows));
    std::copy_n(r, rows, next(solve.r, rows));
    std::copy_n(wide, size_, next(solve.wide, size_));
    std::fill_n(next(solve.x, rows), rows, 0.0);
    Gpu::check(gpu_.upload(space.at, storage, top * 8, stream_));
    next(solve.s, rows);
    next(solve.sum, 3 * sections);

    return solve;
  }

  // A wave changes only the launch geometry. The two sides and every
  // ordered reduction still belong to one system, as does the decision
  // to continue. Completed systems perform no work on subsequent steps.
  void fire(int count) {
    i32 sections = 0;
    for (int i = 0; i < count; ++i) sections = std::max(sections, wave_.equation[i].sections);
    wave_.b = 0;
    i64 work = 0;
    for (int i = 0; i < count; ++i) work += wave_.equation[i].rows;
    const int columns = count <= 4 ? 4 : 8;
    if (count > 1 && work > size_ * (columns / 2)) {
      if (!interleaved_.at) try {
          interleaved_ = Remote(gpu_, 16 * kWave * size_, false);
        } catch (const std::bad_alloc&) {
        }
      if (interleaved_.at) {
        wave_.n = static_cast<int>(size_);
        wave_.count = count;
        wave_.b = columns;
        wave_.w = interleaved_.at;
        wave_.y = interleaved_.at + 8 * size_ * columns;
      }
    }
    void* args[] = {&wave_};
    if (wave_.b) gpu_.run(Gpu::kHeatRepack, stream_, (size_ * columns + 255) / 256, 1, 0, args);
    bool running;
    do {
      for (int j = 0; j < 8; ++j) {
        if (wave_.b) gpu_.run(Gpu::kHeatProduct, stream_, (size_ * columns * 1 + 255) / 256, 1, 0, args);
        else gpu_.run(Gpu::kHeatGather, stream_, sections, 8 * count, 0, args);
        gpu_.run(Gpu::kHeatApply, stream_, sections, count, 0, args);
        gpu_.run(Gpu::kHeatStep, stream_, 1, count, 0, args);
        gpu_.run(Gpu::kHeatResidual, stream_, sections, count, 0, args);
        gpu_.run(Gpu::kHeatCorrect, stream_, 1, count, 0, args);
        gpu_.run(Gpu::kHeatAdvance, stream_, sections, count, 0, args);
      }
      for (int i = 0; i < count; ++i) {
        const auto& solve = wave_.equation[i];
        Gpu::check(gpu_.download(address(i, solve.step), solve.step, 16, stream_));
      }
      Gpu::check(gpu_.wait(stream_));
      running = false;
      for (int i = 0; i < count; ++i) {
        const auto& solve = wave_.equation[i];
        const double done = *address(i, solve.step);
        if (done < 0.0) throw std::domain_error("The connected diffusion operator lost positive curvature.");
        running = running || done == 0.0;
      }
    } while (running);
    for (int i = 0; i < count; ++i) {
      const auto& solve = wave_.equation[i];
      Gpu::check(gpu_.download(address(i, solve.x), solve.x, solve.rows * 8, stream_));
    }
    Gpu::check(gpu_.wait(stream_));
  }
  double* address(int slot, Address at) {
    Remote& each = (slot ? rest_[slot - 1] : area_);
    return each.as<double>() + (at - each.at) / 8;
  }
  double result(int i, double* x) {
    const auto& q = wave_.equation[i];
    std::copy_n(address(i, q.x), q.rows, x);
    return address(i, q.step)[1];
  }
  static constexpr int kWave = 8;
  bool reserve(i64 count) {
    gpu_.attach();
    try {
      for (int i = 0; i < count - 1; ++i)
        if (!rest_[i].at) rest_[i] = Remote(gpu_, workspace_, true);
      return true;
    } catch (const std::bad_alloc&) {
      return false;
    }
  }
  template <class Pack, class Geometry>
  void many(Pack* const* pair, int count, Geometry* answers) {
    std::lock_guard<std::mutex> guard(turn_);
    gpu_.attach();
    int issued = 0;
    for (int i = 0; i < count; ++i) {
      auto& b = *pair[i];
      if (b.submit_) {
        wave_.equation[issued] = encode(issued, b.n_, b.pieces_, b.segment_, b.conductance_, b.tolerance_, b.null_column_, b.heat_, b.rho_, b.coarse_,
                                        b.root_.data(), b.inverse_.data(), b.column_.data(), b.p_.data(), b.r_.data(), b.wide_.data());
        ++issued;
      }
    }
    if (!issued) return;
    fire(issued);
    issued = 0;
    for (int i = 0; i < count; ++i)
      if (pair[i]->submit_) answers[i].residual = result(issued++, pair[i]->x_.data());
  }

  struct Slices {
    int n, sites, spans, stripes;
    Address ptr, col, area, rank, order, offset, place, base, length, reserve, segment, packed, tail, head, out, table;
  };

  template <class Graph>
  void prepare(const Graph& g) {
    if (slice_area_.at) return;
    const i64 spans = (size_ + 255) / 256, edges = g.ptr[size_];
    const i64 bytes = 8 * (4 * size_ + 2 * spans * spans + 1);
    slice_io_ = Remote(gpu_, bytes, true);
    auto area = Remote(gpu_, edges * 8, false);
    for (i64 off = 0; off < edges; off += bytes / 8) {
      const i64 length = std::min<i64>(edges - off, bytes / 8);
      std::memcpy(slice_io_.host, g.contact_area.data() + off, length * 8);
      Gpu::check(gpu_.upload(area.at + off * 8, slice_io_.host, length * 8, slice_q_));
      Gpu::check(gpu_.wait(slice_q_));
    }
    slice_area_ = std::move(area);
  }
  // A signed scan visits the same edges as a contour but does not enumerate
  // the cuts inside each span. When a single level remains we may also need
  // the edge ids that straddle that span. Re-send ranks on every operation:
  // another equation may have used the same stream in the meantime.
  template <class Graph>
  bool flux(const Graph& g, i64 n, const i32* rank, double* row, int cut, std::vector<u64>& keys) {
    std::lock_guard<std::mutex> lock(slice_lock_);
    gpu_.attach();
    prepare(g);
    Slices s{};
    s.n = static_cast<int>(n);
    s.sites = static_cast<int>(size_);
    s.ptr = ptr_.at;
    s.col = col_.at;
    s.area = slice_area_.at;
    s.rank = slice_io_.at;
    s.reserve = s.rank + ((size_ + 1) / 2) * 8;
    s.out = s.reserve + 8;
    std::memcpy(slice_io_.host, rank, 4 * size_);
    *reinterpret_cast<u64*>(static_cast<char*>(slice_io_.host) + (s.reserve - s.rank)) = 0;
    Gpu::check(gpu_.upload(s.rank, slice_io_.host, s.out - s.rank, slice_q_));
    u32 room = static_cast<u32>(size_ / 8);
    void* args[] = {&s, &cut, &room};
    const auto blocks = static_cast<unsigned>((size_ + 7) / 8);
    if (cut < 0) {
      gpu_.run(Gpu::kFlux, slice_q_, blocks, 1, 0, args);
      Gpu::check(gpu_.download(slice_io_.host, s.out, n * 8, slice_q_));
      Gpu::check(gpu_.wait(slice_q_));
      std::copy_n(slice_io_.as<double>(), n, row);
      return true;
    }
    gpu_.run(Gpu::kAcross, slice_q_, blocks, 1, 0, args);
    Gpu::check(gpu_.download(slice_io_.host, s.reserve, (room + 1) * 8, slice_q_));
    Gpu::check(gpu_.wait(slice_q_));
    const u32 total = *slice_io_.as<u32>();
    if (total > room) return false;
    const u64* data = slice_io_.as<u64>() + 1;
    keys.assign(data, data + total);
    return true;
  }

  // A second independent queue so that ranking one solve does not
  // serialize the next solve. Host storage is bounded by the rank and
  // cut vectors and the table of contact between spans.
  template <class Graph>
  bool cuts(const Graph& g, i64 n, const i32* rank, double* out, double* table) {
    std::lock_guard<std::mutex> lock(slice_lock_);
    gpu_.attach();
    prepare(g);
    if (!slice_buffer_.at) {
      const i64 spans = (size_ + 255) / 256, stripes = (size_ + 7) / 8;
      const i64 edges = g.ptr[size_];
      slice_buffer_ = Remote(gpu_, 8 * (2 * size_ + 2 * edges + 1 + spans * spans) + 4 * (size_ + stripes * spans), false);
    }
    Slices s{};
    s.n = static_cast<int>(n);
    s.sites = static_cast<int>(size_);
    s.spans = (s.n + 255) / 256;
    s.stripes = (s.n + 7) / 8;
    s.ptr = ptr_.at;
    s.col = col_.at;
    s.area = slice_area_.at;
    s.rank = slice_io_.at;
    s.out = s.rank + ((size_ + 1) / 2) * 8;
    s.table = s.out + n * 8;
    const i64 edges = g.ptr[size_], pairs = s.spans * s.spans;
    s.tail = slice_buffer_.at;
    s.head = s.tail + n * 8;
    s.packed = s.head + n * 8;
    s.place = s.packed + edges * 8;
    s.segment = s.place + edges * 4;
    s.base = s.segment + edges * 4;
    s.length = s.base + pairs * 4;
    s.reserve = s.length + pairs * 4;
    s.order = s.reserve + 4;
    s.offset = s.order + n * 4;
    std::memcpy(slice_io_.host, rank, 4 * size_);
    Gpu::check(gpu_.upload(s.rank, slice_io_.host, 4 * size_, slice_q_));
    void* args[] = {&s};
    gpu_.run(Gpu::kInvertRank, slice_q_, (s.sites + 255) / 256, 1, 0, args);
    gpu_.run(Gpu::kNumberLinks, slice_q_, (s.stripes + 7) / 8, 1, 0, args);
    for (Gpu::Kernel k : {Gpu::kLocateLinks, Gpu::kTransposeLinks, Gpu::kOuterArea, Gpu::kInnerArea}) gpu_.run(k, slice_q_, s.spans, 1, 0, args);
    Gpu::check(gpu_.download(slice_io_.host, s.out, (n + pairs) * 8, slice_q_));
    Gpu::check(gpu_.wait(slice_q_));
    std::memcpy(out, slice_io_.host, n * 8);
    std::memcpy(table, slice_io_.as<double>() + n, pairs * 8);
    return true;
  }

 private:
  Remote upload(const void* raw, std::size_t bytes, std::size_t tile) {
    Remote out(gpu_, bytes, false);
    for (std::size_t i = 0; i < bytes; i += tile) {
      const std::size_t n = std::min(bytes - i, tile);
      std::memcpy(area_.host, static_cast<const char*>(raw) + i, n);
      Gpu::check(gpu_.upload(out.at + i, area_.host, n, stream_));
      Gpu::check(gpu_.wait(stream_));
    }
    return out;
  }
  Gpu& gpu_;
  i64 size_;
  std::mutex turn_;
  detail::Queue stream_, slice_q_;
  std::mutex slice_lock_;
  Remote slice_io_, slice_area_, slice_buffer_;
  std::size_t workspace_;
  Remote interleaved_;
  struct Wave {
    Equation equation[kWave];
    Address w, y, order;
    int n, count, b;
  } wave_{};
  Remote rest_[kWave - 1];
  Remote area_, ptr_, col_, energy_, order_;
};

}  // namespace fissure
