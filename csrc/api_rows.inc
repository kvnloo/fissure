
// ---------------------------------------------------------------------- rows
extern "C" int fissure_extent(const Source* s, double* low, double* high, i32* finite, int threads) {
  return guard([&] { *finite = extent(*s, low, high, threads); });
}
extern "C" int fissure_totals(const Source* s, i64* sums, int threads) {
  return guard([&] { exact_sums(*s, sums, threads); });
}
extern "C" int fissure_order(const Source* s, u32* order, u8* repeated, int threads) {
  return guard([&] { canonical_order(*s, order, repeated, threads); });
}
extern "C" int fissure_digest(const Source* s, u64* out, int threads) {
  return guard([&] { *out = digest(*s, threads); });
}
// All rows, normalized.
extern "C" int fissure_load(const Source* s, double* out, int threads) {
  return guard([&] {
    parallel_for(s->n, std::max<i64>(1, 65536 / std::max<i64>(1, s->d)), threads, [&](i64 a, i64 b, int) {
      for (i64 i = a; i < b; ++i) load_normalized(*s, i, out + i * s->d);
    });
  });
}
extern "C" int fissure_sums(const Source* s, const i32* label, const i64* count, i64 k, double* sums, double* mass, int threads) {
  return guard([&] { group_sums(*s, label, count, k, sums, mass, threads); });
}
extern "C" int fissure_landmarks(const Source* s, const u32* rows, i64 atoms, i64 charts, i64 capacity, i64* chosen, int threads) {
  return guard([&] { landmarks(*s, rows, atoms, charts, capacity, chosen, threads); });
}
extern "C" int fissure_quadrature(const Source* s, const u32* order, const i64* starts, i64 atoms, i64 observations, const i64* chosen,
                                  i64 capacity, i64 whole, double* table, u32* place, i64* mass, double* spread, u16* owner, int threads) {
  return guard([&] { quadrature(*s, order, starts, atoms, observations, chosen, capacity, whole != 0, table, place, mass, spread, owner, threads); });
}

// Directions in which the rows vary: squared singular values, ascending, and,
// when there are fewer than d of them, an orthonormal basis (d x r).
extern "C" i64 fissure_span(const Source* s, const u32* rows, i64 n, double* value, double* axes, int threads) {
  i64 rank = -1;
  guard([&] {
    Buffer<double> basis;
    rank = span(n, s->d, [&](i64 a, i64 b, double* x) { load_rows(*s, b - a, [&](i64 t) { return rows[a + t]; }, x); }, value, basis, threads);
    if (basis.size()) std::copy_n(basis.data(), basis.size(), axes);
  });
  return rank;
}

// File-backed variants of the same row kernels. The descriptor is borrowed
// for the fit; no filename is looked up by the native library.
extern "C" void* fissure_pages(const Source* s, i64 file) {
  std::unique_ptr<RowPages> p;
  guard([&] { p=std::make_unique<RowPages>(*s,static_cast<int>(file)); });
  return p.release();
}
extern "C" void fissure_pages_free(void* p) { delete static_cast<RowPages*>(p); }
extern "C" int fissure_retire(const Source* s) {
  return guard([&] { RowPages::retire(s->data,s->n*s->row_stride); });
}
extern "C" int fissure_paged_extent(const Source* s, double* low, double* high, i32* finite, void* p, int threads) {
  return guard([&] {
    std::fill_n(low,s->d,kInf); std::fill_n(high,s->d,-kInf); *finite=1;
    std::vector<double> lo(static_cast<std::size_t>(s->d)), hi(static_cast<std::size_t>(s->d));
    static_cast<RowPages*>(p)->original(*s,[&](const Source& part,i64) {
      *finite &= extent(part,lo.data(),hi.data(),threads);
      for (i64 j=0; j<s->d; ++j) {
        low[j]=std::min(low[j],lo[j]); high[j]=std::max(high[j],hi[j]);
      }
    });
  });
}
extern "C" int fissure_paged_totals(const Source* s, i64* sums, void* p, int threads) {
  return guard([&] {
    std::fill_n(sums,s->d*kDigits,0);
    std::vector<i64> digits(static_cast<std::size_t>(s->d*kDigits));
    static_cast<RowPages*>(p)->original(*s,[&](const Source& part,i64) {
      exact_sums(part,digits.data(),threads);
      for (i64 j=0; j<s->d*kDigits; ++j) sums[j]+=digits[j];
    });
  });
}
extern "C" int fissure_paged_order(const Source* s,u32* order,u8* repeated,void* p,int threads) {
  return guard([&] {
    canonical_order(*s,order,repeated,threads,static_cast<RowPages*>(p));
    RowPages::retire(s->data,s->n*s->row_stride);
  });
}
extern "C" int fissure_paged_arrange(const Source* s,const u32* order,void* p,int threads) {
  return guard([&] { static_cast<RowPages*>(p)->arrange(*s,order,threads); });
}
extern "C" int fissure_paged_landmarks(const Source* s, const u32* rows, i64 atoms, i64 charts, i64 capacity, i64* chosen,
                                        const i64* starts, void* p, int threads) {
  return guard([&] { landmarks(*s,rows,atoms,charts,capacity,chosen,threads,static_cast<RowPages*>(p),starts); });
}
extern "C" int fissure_paged_quadrature(const Source* s, const u32* order, const i64* starts, i64 atoms, i64 observations, const i64* chosen,
                       i64 capacity, i64 whole, double* table, u32* place, i64* mass, double* spread, u16* owner, void* p,int threads) {
  return guard([&] { quadrature(*s,order,starts,atoms,observations,chosen,capacity,whole!=0,table,place,mass,spread,owner,threads,static_cast<RowPages*>(p)); });
}
extern "C" i64 fissure_paged_span(const Source* s, const u32*, i64 n, double* value, double* axes, void* p, int threads) {
  i64 rank=-1;
  guard([&] {
    Buffer<double> basis;
    auto& pages=*static_cast<RowPages*>(p);
    rank=span(n,s->d,[&](i64 a,i64 b,double* x){ pages.load(*s,a,b,x); },value,basis,threads);
    if (basis.size()) std::copy_n(basis.data(),basis.size(),axes);
    pages.release();
  });
  return rank;
}

extern "C" int fissure_gather_sites(const Source* s, const u32* rows, i64 count, void* out) {
  return guard([&] {
    RowPages pages(*s,-1);
    Buffer<u8> data;
    const Source sites=pages.references(*s,rows,count,data);
    std::memcpy(out,sites.data,static_cast<std::size_t>(count*sites.row_stride));
  });
}
