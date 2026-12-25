// Candidate neighbours on a CUDA device. Tables lie coordinate after coordinate:
// value h of row i is at h * rows + i. Row counts are padded to multiples of 256.
//
// A score is x . y - bias(y); references with the highest scores are nearest.
// Scores carry a rounding error; `margin` is twice its bound, so whatever lies
// within the margin of the k-th best score is handed back to be measured.
typedef unsigned int u32;

// Unsigned keys in ascending order, best score first.
static __device__ __forceinline__ u32 key_of(float score) {
  const u32 b = __float_as_uint(score);
  return b >> 31 ? b : ~b & 0x7fffffffu;
}
static __device__ __forceinline__ float score_of(u32 key) { return __uint_as_float(key >> 31 ? key : ~key & 0x7fffffffu); }

// Lowest score that may still belong to a reference as good as `bar`.
static __device__ __forceinline__ float least(float bar, float margin) { return bar - margin - fabsf(bar) * 2.4e-7f - 1.2e-38f; }

// One thread forms the products of 8 queries with 8 references.
struct Tile {
  float at[8][8];
  __device__ __forceinline__ Tile(const float* query, long queries, const float* ref, long refs, int d) {
#pragma unroll
    for (int q = 0; q < 8; ++q) {
#pragma unroll
      for (int r = 0; r < 8; ++r) at[q][r] = 0.0f;
    }
    for (int h = 0; h < d; ++h, query += queries, ref += refs) {
      const float4 a0 = *reinterpret_cast<const float4*>(query), a1 = *reinterpret_cast<const float4*>(query + 4);
      const float4 b0 = *reinterpret_cast<const float4*>(ref), b1 = *reinterpret_cast<const float4*>(ref + 4);
      const float a[8] = {a0.x, a0.y, a0.z, a0.w, a1.x, a1.y, a1.z, a1.w};
      const float b[8] = {b0.x, b0.y, b0.z, b0.w, b1.x, b1.y, b1.z, b1.w};
#pragma unroll
      for (int q = 0; q < 8; ++q) {
#pragma unroll
        for (int r = 0; r < 8; ++r) at[q][r] = fmaf(a[q], b[r], at[q][r]);
      }
    }
  }
};

// out[q * refs + r] = x_q . y_r. A block of 256 threads: 64 queries, 256 references.
extern "C" __global__ void products(const float* query, long queries, const float* ref, long refs, int d, float* out) {
  const int q0 = blockIdx.y * 64 + threadIdx.x / 32 * 8, r0 = blockIdx.x * 256 + threadIdx.x % 32 * 8;
  const Tile t(query + q0, queries, ref + r0, refs, d);
#pragma unroll
  for (int q = 0; q < 8; ++q) {
    float4* to = reinterpret_cast<float4*>(out + (q0 + q) * refs + r0);
    to[0] = make_float4(t.at[q][0], t.at[q][1], t.at[q][2], t.at[q][3]);
    to[1] = make_float4(t.at[q][4], t.at[q][5], t.at[q][6], t.at[q][7]);
  }
}

// k-th smallest of `count` keys in shared memory, eight bits at a time, by all 256 threads.
static __device__ u32 smallest(const u32* key, int count, int k, u32* tally) {
  const int me = threadIdx.x;
  u32 found = 0;
  int before = 0;
  for (int shift = 24; shift >= 0; shift -= 8) {
    tally[me] = 0;
    __syncthreads();
    for (int i = me; i < count; i += 256) {
      if (shift == 24 || key[i] >> (shift + 8) == found) atomicAdd(&tally[key[i] >> shift & 255u], 1u);
    }
    __syncthreads();
    int c = 0;
    while (c < 255 && before + (int)tally[c] < k) before += tally[c++];
    found = found << 8 | (u32)c;
    __syncthreads();
  }
  return found;
}

// For every query the references that may be among its k nearest. A block of
// 256 threads serves one query. The best of each of 256 * parts disjoint sets of
// references gives a first bar: k of those bests reach it. What reaches the bar is
// listed, and the exact k-th best score of the list gives the final one.
// found[q] is the number listed; above `room` the list is incomplete.
extern "C" __global__ void candidates(const float* score, const float* bias, long refs, int n, const float* margin, int self,
                                      int k, int parts, int room, u32* id, u32* found) {
  extern __shared__ u32 pool[];
  const int q = blockIdx.x, me = threadIdx.x, own = self < 0 ? -1 : self + q;
  u32 *tally = pool, *count = pool + 256, *best = pool + 258, *key = best, *which = best + room;
  score += q * refs;
  for (int p = 0; p < parts; ++p) best[p * 256 + me] = 0xffffffffu;
  for (int r = me, p = 0; r < n; r += 256, p = p + 1 == parts ? 0 : p + 1) {
    if (r == own) continue;
    const u32 v = key_of(score[r] - bias[r]);
    if (v < best[p * 256 + me]) best[p * 256 + me] = v;
  }
  __syncthreads();
  float bar = score_of(smallest(best, 256 * parts, k, tally));
  if (!me) count[0] = count[1] = 0;
  __syncthreads();
  float low = least(bar, margin[q]);
  for (int r = me; r < n; r += 256) {
    const float s = score[r] - bias[r];
    if (!(s >= low) || r == own) continue;
    const u32 at = atomicAdd(&count[0], 1u);
    if (at < (u32)room) {
      key[at] = key_of(s);
      which[at] = r;
    }
  }
  __syncthreads();
  const int listed = count[0];
  if (listed > room) {
    if (!me) found[q] = listed;
    return;
  }
  bar = score_of(smallest(key, listed, k < listed ? k : listed, tally));
  low = least(bar, margin[q]);
  for (int i = me; i < listed; i += 256) {
    if (score_of(key[i]) >= low) id[(long)q * room + atomicAdd(&count[1], 1u)] = which[i];
  }
  __syncthreads();
  if (!me) found[q] = count[1];
}

struct Closest {
  float first, second;  // the two best scores
  u32 id;               // of the best one
  __device__ __forceinline__ void meet(float score, u32 r) {
    if (score > first) {
      second = first;
      first = score;
      id = r;
    } else if (score > second) {
      second = score;
    }
  }
  __device__ __forceinline__ void meet(const Closest& o) {
    if (o.first > first) {
      second = first > o.second ? first : o.second;
      first = o.first;
      id = o.id;
    } else if (o.first > second) {
      second = o.first;
    }
  }
};

// The best reference of 64 queries among 256, one column of `part` per block.
extern "C" __global__ void closest(const float* query, long queries, const float* ref, const float* bias, long refs, int n, int d, Closest* part) {
  __shared__ Closest seen[64][32];
  const int me = threadIdx.x, q0 = me / 32 * 8, r0 = blockIdx.x * 256 + me % 32 * 8, row = blockIdx.y * 64;
  const Tile t(query + row + q0, queries, ref + r0, refs, d);
  float shift[8];
#pragma unroll
  for (int r = 0; r < 8; ++r) shift[r] = r0 + r < n ? bias[r0 + r] : 3.4e38f;
#pragma unroll
  for (int q = 0; q < 8; ++q) {
    Closest c = {-3.4e38f, -3.4e38f, 0u};
#pragma unroll
    for (int r = 0; r < 8; ++r) c.meet(t.at[q][r] - shift[r], r0 + r);
    seen[q0 + q][me % 32] = c;
  }
  __syncthreads();
  if (me >= 64) return;
  Closest c = seen[me][0];
  for (int i = 1; i < 32; ++i) c.meet(seen[me][i]);
  part[(long)(row + me) * (refs / 256) + blockIdx.x] = c;
}

// The nearest reference of every query, or the top bit when a second one is within the margin.
extern "C" __global__ void decide(const Closest* part, int parts, int queries, const float* margin, u32* id) {
  const int q = blockIdx.x * 256 + threadIdx.x;
  if (q >= queries) return;
  Closest c = part[(long)q * parts];
  for (int p = 1; p < parts; ++p) c.meet(part[(long)q * parts + p]);
  id[q] = c.id | (c.second >= least(c.first, margin[q]) ? 0x80000000u : 0u);
}

// Rows grouped by proposal, packed once. An assignment or a merge never
// moves rows on the device: it only concatenates their group ranges.
extern "C" __global__ void pack_rows(const double* rows, long offset, long count, long features, long stride, double* matrix) {
  __shared__ double tile[32][33];
  const int x = threadIdx.x % 32, y = threadIdx.x / 32;
  const long base = 32L * blockIdx.x, start = 32L * blockIdx.y;
  for (int q = y; q < 32; q += 8) {
    if (base + q < count && start + x < features) tile[q][x] = rows[(base + q) * features + start + x];
  }
  __syncthreads();
  for (int q = y; q < 32; q += 8) {
    if (base + x < count && start + q < features) matrix[(start + q) * stride + offset + base + x] = tile[x][q];
  }
}

// The CPU dot product: eight independent accumulators, a fixed tree, then
// the tail. Subtractions, products and additions are individually rounded.
static __device__ __forceinline__ double line_at(const double* data, long stride, long d, const double* center, const double* axis) {
  double sums[8] = {};
  long h = 0;
  for (; h + 8 <= d; h += 8) {
#pragma unroll
    for (int j = 0; j < 8; ++j) {
      const double x = __dsub_rn(data[(h+j)*stride],center[h+j]);
      sums[j] = __dadd_rn(sums[j], __dmul_rn(x,axis[h+j]));
    }
  }
  double s = ((sums[0] + sums[4]) + (sums[2] + sums[6])) + ((sums[1] + sums[5]) + (sums[3] + sums[7]));
  for (; h < d; ++h) s = __dadd_rn(s,__dmul_rn(__dsub_rn(data[h*stride],center[h]),axis[h]));
  return s;
}

using U64 = unsigned long long;
// The same logarithmic bin index as detail::rung. The bin count is twice
// half. Buffer entries hold unsigned count, two's-complement sum and a
// 128-bit square sum, low word first. Integers commute, including the carry.
static __device__ __forceinline__ int index_of(long long q, int fine, int half) {
  const U64 m = (U64)(q < 0 ? -q : q);
  const int shift = max(0, 63-fine-__clzll(m|1ull));
  const int at = (shift << fine) + (int)(m >> shift);
  return q < 0 ? half - at : half + at;
}

// One block per piece of 256 rows in the original order of either side.
// The table of pairs (end, displacement) maps each piece to packed rows.
extern "C" __global__ void project_line(const double* data, long stride, long d, long a, long b,
    double left, double right, double units, const double* v, const long* list, int ranges,
    int fine, int half, long long* fixed, U64* bins, double* totals) {
  const int lane = threadIdx.x;
  const long pieces = (a + 255)/256;
  const bool second = blockIdx.x >= pieces;
  const long first = 256*((long)blockIdx.x - (second ? pieces : 0));
  const long size = second ? b : a;
  const long i = first + lane + (second ? a : 0);
  __shared__ double cube[256];
  if (first + lane < size) {
    int lo = 0, hi = ranges;
    while (lo < hi) {
      const int m = lo + (hi-lo)/2;
      if (i < list[2*m]) hi = m;
      else lo = m + 1;
    }
    const double u = line_at(data + (i + list[2*lo+1]),stride,d,v + (second ? 2*d : d),v);
    cube[lane] = __dmul_rn(__dmul_rn(u,u),u);
    const double y = __dmul_rn(__dadd_rn(u,second ? right : left),units);
    const long long q = __double2ll_rn(fmax(-double(1ULL << 61),fmin(y,double(1ULL << 61))));
    fixed[i] = q;
    U64* cell = bins + 4 * index_of(q,fine,half);
    const U64 t = (U64)(q < 0 ? -q : q), low = t * t, high = __umul64hi(t,t);
    atomicAdd(cell, 1ULL);
    atomicAdd(cell + 1, (U64)q);
    const U64 before = atomicAdd(cell + 2, low);
    atomicAdd(cell + 3, high + (before + low < before));
  }
  __syncthreads();
  if (!lane) {
    double sum = 0.0;
    for (int j = 0; j < 256 && first + j < size; ++j) sum = __dadd_rn(sum,cube[j]);
    totals[blockIdx.x] = sum;
  }
}

extern "C" __global__ void select_line(const long long* fixed, long count, int fine, int half,
                                         const unsigned char* open, u32* found, U64* key) {
  const long i = 256L * blockIdx.x + threadIdx.x;
  if (i < count) {
    const long long q = fixed[i];
    if (open[index_of(q,fine,half)]) key[atomicAdd(found,1u)] = (U64)q ^ (1ull << 63);
  }
}

// Conjugate gradients in the original scaled coordinates. Every reduction
// has a specified order: eight lanes inside a segment, ordered rows at its
// tail, then the segments of each side, and finally the original pieces.
namespace heat {
struct Equation {
  int rows, parts, sections, split;
  const long* ptr;
  const unsigned short* col;
  const double* energy;
  const int4* range;  // lo, hi, graph offset, 2*piece + side
  const int* begin;  // first segment of each piece
  const double* coarse;
  double *root, *inverse, *column, *p, *r, *wide, *x, *s, *sum, *step;
};
// The recurrence state is small enough to keep in one cache line per phase.
enum Field { kDone, kValue, kScale, kTolerance, kNullLeft, kNullRight, kHeatLeft, kHeatRight,
             kRho, kJump, kStep, kLeakLeft, kLeakRight, kKeep, kDriftLeft, kDriftRight, kLift };
static __device__ __forceinline__ double reduce8(const double* lane) {
  return ((lane[0]+lane[4])+(lane[2]+lane[6]))+((lane[1]+lane[5])+(lane[3]+lane[7]));
}
static __device__ __forceinline__ double product(double a,double b) { return __dmul_rn(a,b); }
static __device__ __forceinline__ double total(const double* a,int n) {
  double v = 0.0;
  for (int i=0; i<n; ++i) v = __dadd_rn(v,a[i]);
  return v;
}
// All terms have already been multiplied with round-to-nearest.
template<int N>
static __device__ __forceinline__ void terms(const Equation& q, int n, double a, double b, double c) {
  const int t = threadIdx.x;
  __shared__ double part[N][256];
  part[0][t] = a;
  part[1][t] = b;
  if (N == 3) part[2][t] = c;
  __syncthreads();
  double z = 0.0;
  const int col = t/8, lane = t%8;
  const int end = n/8*8;
  if (col < N) {
    for (int j=lane; j<end; j+=8) z = __dadd_rn(z,part[col][j]);
  }
  __syncthreads();
  // A tail shorter than eight must remain untouched.
  if (col < N && end) part[col][lane] = z;
  __syncthreads();
  if (t < N) {
    double s = end ? reduce8(part[t]) : 0.0;
    for (int j=end; j<n; ++j) s = __dadd_rn(s,part[t][j]);
    q.sum[t*q.sections+blockIdx.x] = s;
  }
}
static __device__ __forceinline__ double contact(const Equation& q,int i) {
  const long end = q.ptr[i+1];
  double acc[8] = {};
  long p = q.ptr[i];
  for (; p+8<=end; p+=8) {
#pragma unroll
    for (int j=0; j<8; ++j) acc[j] = __dadd_rn(acc[j], product(q.energy[p+j],q.wide[q.col[p+j]]));
  }
  double s = reduce8(acc);
  for (; p<end; ++p) s = __dadd_rn(s,product(q.energy[p],q.wide[q.col[p]]));
  return s;
}
}  // namespace heat

extern "C" __global__ void heat_apply(heat::Equation q) {
  using namespace heat;
  if (q.step[kDone]) return;
  const int4 a = q.range[blockIdx.x];
  const int i = a.x + threadIdx.x;
  double u=0.0,v=0.0,w=0.0;
  if (i<a.y) {
    const double s=q.s[i];
    u = product(q.column[i],q.p[i]); v = product(q.p[i],s); w = product(q.root[i],s);
  }
  terms<3>(q,a.y-a.x,u,v,w);
}

extern "C" __global__ void heat_step(heat::Equation q) {
  using namespace heat;
  if (q.step[kDone]) return;
  __shared__ double sums[3*512], full[4];
  const int t = threadIdx.x, s = q.sections;
  for (int j=t; j<3*s; j+=256) sums[j] = q.sum[j];
  __syncthreads();
  if (t < 4) {
    const int first = t < 3 ? t*s : 2*s+q.split;
    const int count = t < 2 ? s : (t == 2 ? q.split : s-q.split);
    full[t] = total(sums+first,count);
  }
  __syncthreads();
  double* st=q.step;
  const double along=full[0], curvature = full[1] - product(along,along);
  if (!(curvature>0.0)) {
    if (!t) st[kDone] = -1.0;
    return;
  }
  if (t<2) st[kLeakLeft+t] = __ddiv_rn(full[2+t]-product(along,st[kNullLeft+t]),st[kHeatLeft+t]);
  if (!t) {
    const double step = __ddiv_rn(st[kRho],curvature);
    st[kValue] = __dadd_rn(st[kValue],product(product(st[kScale],step),st[kRho]));
    st[kJump]=along; st[kStep]=step;
  }
}

extern "C" __global__ void heat_residual(heat::Equation q) {
  using namespace heat;
  const double* st=q.step;
  if (st[kDone]) return;
  const int4 a=q.range[blockIdx.x];
  const int i=a.x+threadIdx.x;
  double u=0.0,v=0.0;
  if (i<a.y) {
    q.x[i] = __dadd_rn(q.x[i],product(st[kStep],q.p[i]));
    const double s=q.s[i]-product(q.column[i],st[kJump])-product(q.root[i],st[kLeakLeft+(a.w&1)]);
    const double r=q.r[i]-product(st[kStep],s);
    q.r[i]=r; u=product(r,r); v=product(q.root[i],r);
  }
  terms<2>(q,a.y-a.x,u,v,0.0);
}

// One correction on the coarse proposal space, in its original order. The
// matrix is packed by column, so a warp reads neighbouring coefficients.
extern "C" __global__ void heat_correct(heat::Equation q) {
  using namespace heat;
  double* st=q.step;
  if (st[kDone]) return;
  __shared__ double sum[2*512], inner[256], work[256], full[3];
  const int t=threadIdx.x, s=q.sections, m=q.parts;
  for (int j=t; j<2*s; j+=256) sum[j]=q.sum[j];
  __syncthreads();
  if (t<3) {
    const int first=t<2?t*s:s+q.split;
    const int count=t==0?s:(t==1?q.split:s-q.split);
    full[t]=total(sum+first,count);
  }
  if (t<m) inner[t]=total(sum+s+q.begin[t],q.begin[t+1]-q.begin[t]);
  __syncthreads();
  if (t<m) {
    double acc[8]={};
    int j=0;
    for (; j+8<=m; j+=8) {
#pragma unroll
      for (int l=0; l<8; ++l) acc[l]=__dadd_rn(acc[l],product(q.coarse[(j+l)*m+t],inner[j+l]));
    }
    double y=reduce8(acc);
    for (; j<m; ++j) y=__dadd_rn(y,product(q.coarse[j*m+t],inner[j]));
    st[kLift+t]=y;
    work[t]=product(y,inner[t]);
  }
  __syncthreads();
  if (t<2) st[kDriftLeft+t]=__ddiv_rn(full[t+1],st[kHeatLeft+t]);
  if (!t) {
    const double rr=full[0]-__ddiv_rn(product(full[1],full[1]),st[kHeatLeft])-__ddiv_rn(product(full[2],full[2]),st[kHeatRight]);
    const double energy=rr+total(work,m);
    st[kKeep]=__ddiv_rn(energy,st[kRho]); st[kRho]=energy;
    if (!(rr>st[kTolerance])) st[kDone]=1.0;
  }
}

extern "C" __global__ void heat_advance(heat::Equation q) {
  using namespace heat;
  const double* st=q.step;
  if (st[kDone]) return;
  const int4 a=q.range[blockIdx.x];
  const int i=a.x+threadIdx.x;
  if (i<a.y) {
    const double r=q.r[i]-product(q.root[i],st[kDriftLeft+(a.w&1)]);
    const double p=r+product(q.root[i],st[kLift+(a.w>>1)])+product(st[kKeep],q.p[i]);
    q.r[i]=r; q.p[i]=p; q.wide[i+a.z]=product(q.inverse[i],p);
  }
}

// A group of eight lanes walks a complete row. Warp shuffles perform the
// same folding tree as the host, followed by any remaining terms in order.
extern "C" __global__ void heat_gather(heat::Equation q) {
  using namespace heat;
  if (q.step[kDone]) return;
  const int4 a=q.range[blockIdx.x];
  const int i=a.x+32*blockIdx.y+threadIdx.x/8;
  const unsigned mask=__ballot_sync(0xffffffffu,i<a.y);
  if (i>=a.y) return;
  const int lane=threadIdx.x%8, u=i+a.z;
  const long begin=q.ptr[u],end=q.ptr[u+1];
  const int tail=(int)((end-begin)&7);
  double z=0.0;
  for (long p=begin+lane;p<end-tail;p+=8) z=__dadd_rn(z,product(q.energy[p],q.wide[q.col[p]]));
  const long h=end-tail+lane;
  const double last=lane<tail?product(q.energy[h],q.wide[q.col[h]]):0.0;
  z+=__shfl_down_sync(mask,z,4,8);
  z+=__shfl_down_sync(mask,z,2,8);
  z+=__shfl_down_sync(mask,z,1,8);
#pragma unroll
  for (int j=0; j<7; ++j) {
    const double v=__shfl_sync(mask,last,j,8);
    if (j<tail) z=__dadd_rn(z,v);
  }
  if (!lane) q.s[i]=q.p[i]-product(q.inverse[i],z);
}
