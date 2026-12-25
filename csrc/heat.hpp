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
  DeviceSystem(Gpu& gpu, const Graph& graph) : gpu_(gpu), size_(graph.n) {
    std::lock_guard<std::mutex> guard(gpu_.turn);
    gpu_.attach();
    stream_ = gpu_.streams[0];
    const std::size_t edges = static_cast<std::size_t>(graph.ptr[size_]);
    const std::size_t workspace = 8*(8*size_+16+2*kPieces+1+kPieces*kPieces+5*kSegments);
    area_ = Remote(gpu_, workspace, true);
    ptr_ = upload(graph.ptr.data(), 8*(size_+1), workspace);
    col_ = upload(graph.col.data(), 2*edges, workspace);
    energy_ = upload(graph.energy.data(), 8*edges, workspace);
  }

  // The correction workgroup handles a piece per thread; every segment
  // except the last of a piece is full. Wider systems stay on the host.
  bool fits(i64 pieces, i64 segments, i64 contacts) const {
    return pieces <= kPieces && segments <= kSegments && contacts >= kRows * kRows * 4;
  }

  template <class Segments>
  double solve(i64 rows, i64 parts, const Segments& spans, double scale, double tolerance,
               std::array<double, 2> base, std::array<double, 2> heat, double rho,
               const std::vector<double>& coarse, const double* root, const double* inverse,
               const double* column, const double* p, const double* r, const double* wide, double* x) {
    std::lock_guard<std::mutex> guard(gpu_.turn);
    gpu_.attach();
    const i64 sections = static_cast<i64>(spans.size());
    Equation solve{};
    solve.rows = static_cast<i32>(rows);
    solve.parts = static_cast<i32>(parts);
    solve.sections = static_cast<i32>(sections);
    solve.ptr = ptr_.at; solve.col = col_.at; solve.energy = energy_.at;
    auto* storage = area_.as<double>();
    std::size_t top = 0;
    auto next = [&](Address& slot, i64 words) {
      double* data = storage + top;
      slot = area_.at + top * 8;
      top += static_cast<std::size_t>(words);
      return data;
    };
    auto* range = reinterpret_cast<i32*>(next(solve.range,2*sections));
    auto* begin = reinterpret_cast<i32*>(next(solve.begin,(parts+2)/2));
    for (i32 j = 0; j < solve.sections; ++j) {
      const auto& e = spans[j];
      if (e.hi - e.lo > kRows) throw std::invalid_argument("The diffusion segment is too long.");
      range[4*j] = static_cast<i32>(e.lo); range[4*j+1] = static_cast<i32>(e.hi);
      range[4*j+2] = static_cast<i32>(e.base); range[4*j+3] = 2*e.piece+e.side;
      if (!e.side) ++solve.split;
      if (!j || e.piece != spans[j-1].piece) begin[e.piece] = j;
    }
    begin[parts] = solve.sections;
    double* matrix = next(solve.coarse,parts*parts);
    if (coarse.empty()) std::fill_n(matrix,parts*parts,0.0);
    else for (i64 i = 0; i < parts; ++i) {
      for (i64 j = 0; j < parts; ++j) matrix[j*parts+i] = coarse[i*parts+j];
    }
    double* state = next(solve.step,16 + parts);
    const double initial[] = {0.0, 0.0, scale, tolerance, base[0], base[1], heat[0], heat[1], rho};
    std::copy_n(initial,9,state);
    std::copy_n(root,rows,next(solve.root,rows));
    std::copy_n(inverse,rows,next(solve.inverse,rows));
    std::copy_n(column,rows,next(solve.column,rows));
    std::copy_n(p,rows,next(solve.p,rows));
    std::copy_n(r,rows,next(solve.r,rows));
    std::copy_n(wide,size_,next(solve.wide,size_));
    std::fill_n(next(solve.x,rows),rows,0.0);
    Gpu::check(gpu_.upload(area_.at,storage,top*8,stream_));
    next(solve.s,rows);
    next(solve.sum,3*sections);
    void* args[] = {&solve};
    do {
      // Check the state on the host every eight steps. Each kernel checks
      // it on the device as well, so a converged system stops immediately.
      for (int j=0; j<8; ++j) {
        gpu_.run(Gpu::kHeatGather,stream_,solve.sections,8,0,args);
        gpu_.run(Gpu::kHeatApply,stream_,solve.sections,1,0,args);
        gpu_.run(Gpu::kHeatStep,stream_,1,1,0,args);
        gpu_.run(Gpu::kHeatResidual,stream_,solve.sections,1,0,args);
        gpu_.run(Gpu::kHeatCorrect,stream_,1,1,0,args);
        gpu_.run(Gpu::kHeatAdvance,stream_,solve.sections,1,0,args);
      }
      Gpu::check(gpu_.download(state,solve.step,16,stream_));
      Gpu::check(gpu_.wait(stream_));
    } while (!state[0]);
    if (state[0] < 0.0) throw std::domain_error("The connected diffusion operator lost positive curvature.");
    double* answer = storage + (solve.x - area_.at)/8;
    Gpu::check(gpu_.download(answer,solve.x,rows*8,stream_));
    Gpu::check(gpu_.wait(stream_));
    std::copy_n(answer,rows,x);
    return state[1];
  }

 private:
  Remote upload(const void* raw, std::size_t bytes, std::size_t tile) {
    Remote out(gpu_,bytes,false);
    for (std::size_t i=0; i<bytes; i+=tile) {
      const std::size_t n=std::min(bytes-i,tile);
      std::memcpy(area_.host,static_cast<const char*>(raw)+i,n);
      Gpu::check(gpu_.upload(out.at+i,area_.host,n,stream_));
      Gpu::check(gpu_.wait(stream_));
    }
    return out;
  }
  Gpu& gpu_;
  i64 size_;
  void* stream_ = nullptr;
  Remote area_, ptr_, col_, energy_;
};

}  // namespace fissure
