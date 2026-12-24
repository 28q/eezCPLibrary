---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneWork.hpp
    title: fast/convolution/detail/BoundedMonotoneWork.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_marginal.cpp
    title: benchmarks/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_min_plus.cpp
    title: benchmarks/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_one_width.cpp
    title: benchmarks/bounded_monotone_one_width.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_paper.cpp
    title: benchmarks/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_periods.cpp
    title: benchmarks/bounded_monotone_periods.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_sparse_curvature.cpp
    title: benchmarks/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_structures.cpp
    title: benchmarks/bounded_monotone_structures.cpp
  - icon: ':warning:'
    path: benchmarks/bounded_monotone_value_dual.cpp
    title: benchmarks/bounded_monotone_value_dual.cpp
  - icon: ':warning:'
    path: fast/convolution/BoundedMonotoneMinPlus.hpp
    title: "\u6709\u754C\u5358\u8ABF min-plus \u7573\u307F\u8FBC\u307F"
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_periods.cpp
    title: tests/bounded_monotone_affine_periods.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_affine_pieces.cpp
    title: tests/bounded_monotone_affine_pieces.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_low_runs.cpp
    title: tests/bounded_monotone_low_runs.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_marginal.cpp
    title: tests/bounded_monotone_marginal.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_min_plus.cpp
    title: tests/bounded_monotone_min_plus.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_packed_search.cpp
    title: tests/bounded_monotone_packed_search.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_paper.cpp
    title: tests/bounded_monotone_paper.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_parity.cpp
    title: tests/bounded_monotone_parity.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_sparse_curvature.cpp
    title: tests/bounded_monotone_sparse_curvature.cpp
  - icon: ':warning:'
    path: tests/bounded_monotone_value_dual.cpp
    title: tests/bounded_monotone_value_dual.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePackedSearch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotonePackedSearch.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotonePackedSearch.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePackedSearch.hpp.html\n\
    #line 2 \"fast/convolution/detail/BoundedMonotoneWork.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneWork.hpp.html\n\
    #include <cstdint>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail {\n\
    // Per-call watchdog for heuristic tree searches. Charge expanded dyadic\n// nodes\
    \ once per completed diagonal (or a fixed-size SIMD packet). Every\n// internal\
    \ node has two children, every leaf tests a fixed number of pairs,\n// and root/edge\
    \ work is O(log L) per output. The last group's overshoot is\n// O(min(n,m)).\
    \ No partial output is usable; the public caller starts a fresh\n// exact computation\
    \ if this particular signal is raised.\nstruct TreeBudgetExceeded {};\nstruct\
    \ TreeBudget {\n    std::uint64_t remaining;\n    void charge(std::uint64_t expanded)\
    \ {\n        if (expanded > remaining) throw TreeBudgetExceeded{};\n        remaining\
    \ -= expanded;\n    }\n};\n} // namespace eez::fast::bounded_monotone_min_plus_detail\n\
    #line 4 \"fast/convolution/detail/BoundedMonotonePackedSearch.hpp\"\n#if defined(__SSE2__)\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#line 9 \"fast/convolution/detail/BoundedMonotonePackedSearch.hpp\"\
    \n#include <cstddef>\n#include <immintrin.h>\n#include <limits>\n#include <vector>\n\
    \nnamespace eez::fast::bounded_monotone_min_plus_detail::packed_search {\n\nusing\
    \ Z = std::uint16_t;\ninline constexpr Z inf = std::numeric_limits<std::int16_t>::max();\n\
    \n#if defined(__AVX512BW__)\ninline constexpr int lane_count=32;\nusing Vec=__m512i;\n\
    using Mask=__mmask32;\ninline Vec fill(Z x){return _mm512_set1_epi16(short(x));}\n\
    inline Vec load(const Z* x){return _mm512_loadu_si512(x);}\ninline void store(Z*\
    \ x,Vec v){_mm512_storeu_si512(x,v);}\ninline Vec add(Vec x,Vec y){return _mm512_add_epi16(x,y);}\n\
    inline Vec minimum(Vec x,Vec y){return _mm512_min_epi16(x,y);}\ninline Mask less(Vec\
    \ x,Vec y){return _mm512_cmplt_epi16_mask(x,y);}\ninline bool any(Mask c){return\
    \ c!=0;}\ninline Mask allowed(Vec x){return _mm512_cmpneq_epi16_mask(x,fill(0));}\n\
    inline Mask both(Mask x,Mask y){return x&y;}\ninline Vec blend(Vec x,Vec y,Mask\
    \ m){return _mm512_mask_blend_epi16(m,x,y);}\ninline Z mid(Vec x){return Z(_mm_cvtsi128_si32(_mm512_extracti32x4_epi32(x,2)));}\n\
    #elif defined(__AVX2__)\ninline constexpr int lane_count=16;\nusing Vec=__m256i;\n\
    inline Vec fill(Z x) {return _mm256_set1_epi16(short(x));}\ninline Vec load(const\
    \ Z* x){return _mm256_loadu_si256(reinterpret_cast<const Vec*>(x));}\ninline void\
    \ store(Z* x,Vec v){_mm256_storeu_si256(reinterpret_cast<Vec*>(x),v);}\ninline\
    \ Vec add(Vec x,Vec y){return _mm256_add_epi16(x,y);}\ninline Vec minimum(Vec\
    \ x,Vec y){return _mm256_min_epi16(x,y);}\ninline Vec less(Vec x, Vec y) {\n \
    \   return _mm256_cmpgt_epi16(y,x);\n}\ninline bool any(Vec c){return _mm256_movemask_epi8(c)!=0;}\n\
    inline Vec allowed(Vec x){return x;}\ninline Vec both(Vec x,Vec y){return _mm256_and_si256(x,y);}\n\
    inline Vec blend(Vec x, Vec y, Vec mask){return _mm256_blendv_epi8(x,y,mask);}\n\
    inline Z mid(Vec x){return Z(_mm256_extract_epi16(x,7));}\n#elif defined(__SSE2__)\n\
    inline constexpr int lane_count=8;\nusing Vec=__m128i;\ninline Vec fill(Z x){return\
    \ _mm_set1_epi16(short(x));}\ninline Vec load(const Z* x){return _mm_loadu_si128(reinterpret_cast<const\
    \ Vec*>(x));}\ninline void store(Z* x,Vec v){_mm_storeu_si128(reinterpret_cast<Vec*>(x),v);}\n\
    inline Vec add(Vec x,Vec y){return _mm_add_epi16(x,y);}\ninline Vec less(Vec x,Vec\
    \ y){\n    return _mm_cmpgt_epi16(y,x);\n}\ninline bool any(Vec c){return _mm_movemask_epi8(c)!=0;}\n\
    inline Vec allowed(Vec x){return x;}\ninline Vec both(Vec x,Vec y){return _mm_and_si128(x,y);}\n\
    inline Vec blend(Vec x,Vec y,Vec mask){return _mm_or_si128(_mm_and_si128(mask,y),_mm_andnot_si128(mask,x));}\n\
    inline Vec minimum(Vec x,Vec y){return _mm_min_epi16(x,y);}\ninline Z mid(Vec\
    \ x){return Z(_mm_cvtsi128_si32(_mm_srli_si128(x,4)));}\n#endif\n\n// The input\
    \ scores are residuals (already nonnegative), and b is reversed.\n// init(k) returns\
    \ {certified, feasible upper score}; an unknown upper bound\n// may be UINT32_MAX.\
    \ A hint within a preceding winner's block need not win.\n// It only chooses a\
    \ real pair to test; all pruning depends on exact bounds.\ntemplate<class Init>\n\
    std::vector<std::uint32_t> product(const std::vector<std::uint32_t>& a,\n    \
    \                               const std::vector<std::uint32_t>& rb, Init init,\n\
    \                                   std::size_t minimum_side=8192, TreeBudget*\
    \ budget=nullptr) {\n    const auto shorter=std::min(a.size(),rb.size()),longer=std::max(a.size(),rb.size());\n\
    \    if(shorter<std::max<std::size_t>(16,minimum_side)||longer>1'000'000||longer>8*shorter)return\
    \ {};\n    constexpr int W=lane_count, B=16, base=4;\n    const int n=int(a.size()),m=int(rb.size()),len=n+(m-1);\n\
    \    const auto am=*std::max_element(a.begin(),a.end()),bm=*std::max_element(rb.begin(),rb.end());\n\
    \    if(std::uint64_t(am)+bm>=inf) return {};\n    // Keep the low-band shortcuts\
    \ dominant when they already cover most\n    // outputs; an inexact sampling estimate\
    \ may only decline the fast path.\n    int certified=0;\n    for(int i=0;i<64;++i)\
    \ certified+=init(int(std::int64_t(i)*(len-1)/63)).first;\n    if(certified>=48)\
    \ return {};\n    const std::vector<Z> a0(a.begin(),a.end()), b0(rb.begin(),rb.end());\n\
    \    const int lv=int(std::bit_width(unsigned(std::min(n,m))))-base;\n    std::vector<std::vector<Z>>\
    \ amin(lv),bmin(lv);\n    amin[0].resize(n/B); bmin[0].resize(m-B+1);\n    std::vector<Z>\
    \ prefix(m);\n    for(int i=0;i<n/B;++i)amin[0][i]=*std::min_element(a0.begin()+i*B,a0.begin()+(i+1)*B);\n\
    \    Z u=inf;\n    for(int j=0;j<m;++j) {\n        if(j%B==0)u=inf;\n        prefix[j]=u=std::min(u,b0[j]);\n\
    \    }\n    for(int j=m-1;j>=0;--j) {\n        if(j==m-1||(j+1)%B==0)u=inf;\n\
    \        u=std::min(u,b0[j]);\n        if(j<=m-B)bmin[0][j]=std::min(u,prefix[j+B-1]);\n\
    \    }\n    for(int d=1;d<lv;++d) {\n        const int h=B<<(d-1),D=2*h;\n   \
    \     amin[d].resize(n/D);bmin[d].resize(m-D+1);\n        for(int i=0;i<n/D;++i)amin[d][i]=std::min(amin[d-1][i*2],amin[d-1][i*2+1]);\n\
    \        for(int j=0;j<=m-D;++j)bmin[d][j]=std::min(bmin[d-1][j],bmin[d-1][j+h]);\n\
    \    }\n\n    std::vector<std::uint32_t> out(len);\n    std::array<Z,W> best{},where{},need{};\n\
    \    for(int k=0;k<len;k+=W){\n        const int K=std::min(W,len-k);\n      \
    \  // Lane q is output k+K-1-q. Thus b0[rr+i+q] is contiguous by lane.\n     \
    \   const int rr=m-K-k;\n        const int L=std::max(0,-rr),R=std::min(n,k+1);\n\
    \        int unresolved=0;\n        for(int q=0;q<K;++q){\n            const auto\
    \ [known,upper]=init(k+K-1-q);\n            need[q]=known?Z(0):std::numeric_limits<Z>::max();\n\
    \            best[q]=Z(std::min(upper,std::uint32_t(inf)));\n            if(known)\
    \ continue;\n            ++unresolved;\n            const int d=rr+q,l=std::max(0,-d),r=std::min(n,m-d);\n\
    \            const auto direct=[&](int i){\n                const Z v=Z(a0[i]+b0[d+i]);\n\
    \                if(v<best[q]){best[q]=v;where[q]=Z(i/B);}\n            };\n \
    \           const int hint=std::clamp(int(where[q])*B+B/2,l,r-1);\n          \
    \  direct(hint);direct(std::min(r-1,hint+W));direct(l);direct(r-1);\n        \
    \    // Only these O(W) pairs lie outside the common feasible interval.\n    \
    \        for(int i=l;i<std::min(L,r);++i)direct(i);\n            for(int i=std::max(R,L);i<r;++i)direct(i);\n\
    \            if(K!=W)\n                for(int i=std::max(L,l);i<std::min(R,r);++i)direct(i);\n\
    \        }\n        if(K==W && unresolved && L<R){\n            unsigned expanded=0;\n\
    \            Vec vv=load(best.data()),pp=load(where.data());\n            const\
    \ auto live=allowed(load(need.data()));\n            const auto lower=[&](int\
    \ d,int i){\n                return add(fill(amin[d][i>>(base+d)]),load(bmin[d].data()+(rr+i)));\n\
    \            };\n            const auto search=[&](auto&& self,int d,int i,Vec\
    \ lb)->void{\n                if(!any(both(less(lb,vv),live)))return;\n      \
    \          ++expanded;\n                if(!d){\n                    Vec now=vv;\n\
    \                    for(int j=i;j<i+B;++j)\n                        now=minimum(now,add(fill(a0[j]),load(b0.data()+(rr+j))));\n\
    \                    pp=blend(pp,fill(Z(i/B)),less(now,vv));\n               \
    \     vv=now;\n                }else{\n                    const int h=i+(B<<(d-1));\n\
    \                    const Vec x=lower(d-1,i),y=lower(d-1,h);\n              \
    \      if(mid(x)<=mid(y)){self(self,d-1,i,x);self(self,d-1,h,y);}\n          \
    \          else {self(self,d-1,h,y);self(self,d-1,i,x);}\n                }\n\
    \            };\n            const auto thin=[&](int i){\n                const\
    \ auto t=add(fill(a0[i]),load(b0.data()+(rr+i)));\n                const auto\
    \ c=less(t,vv);\n                vv=blend(vv,t,c);pp=blend(pp,fill(Z(i/B)),c);\n\
    \            };\n            int i=L;\n            for(;i<R&&(i%B);++i)thin(i);\n\
    \            while(R-i>=B){\n                const int lg=int(std::bit_width(unsigned(R-i)))-1;\n\
    \                const int align=i?int(std::countr_zero(unsigned(i))):lg;\n  \
    \              const int d=std::min(align,lg)-base;\n                search(search,d,i,lower(d,i));\n\
    \                i+=B<<d;\n            }\n            for(;i<R;++i)thin(i);\n\
    \            store(best.data(),vv);store(where.data(),pp);\n            if(budget)budget->charge(expanded);\n\
    \        }\n        for(int q=0;q<K;++q)out[k+K-1-q]=best[q];\n    }\n    return\
    \ out;\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::packed_search\n\
    #endif // defined(__SSE2__)\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotonePackedSearch.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotonePackedSearch.hpp.html\n\
    #include \"BoundedMonotoneWork.hpp\"\n#if defined(__SSE2__)\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cstdint>\n#include <cstddef>\n#include\
    \ <immintrin.h>\n#include <limits>\n#include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::packed_search\
    \ {\n\nusing Z = std::uint16_t;\ninline constexpr Z inf = std::numeric_limits<std::int16_t>::max();\n\
    \n#if defined(__AVX512BW__)\ninline constexpr int lane_count=32;\nusing Vec=__m512i;\n\
    using Mask=__mmask32;\ninline Vec fill(Z x){return _mm512_set1_epi16(short(x));}\n\
    inline Vec load(const Z* x){return _mm512_loadu_si512(x);}\ninline void store(Z*\
    \ x,Vec v){_mm512_storeu_si512(x,v);}\ninline Vec add(Vec x,Vec y){return _mm512_add_epi16(x,y);}\n\
    inline Vec minimum(Vec x,Vec y){return _mm512_min_epi16(x,y);}\ninline Mask less(Vec\
    \ x,Vec y){return _mm512_cmplt_epi16_mask(x,y);}\ninline bool any(Mask c){return\
    \ c!=0;}\ninline Mask allowed(Vec x){return _mm512_cmpneq_epi16_mask(x,fill(0));}\n\
    inline Mask both(Mask x,Mask y){return x&y;}\ninline Vec blend(Vec x,Vec y,Mask\
    \ m){return _mm512_mask_blend_epi16(m,x,y);}\ninline Z mid(Vec x){return Z(_mm_cvtsi128_si32(_mm512_extracti32x4_epi32(x,2)));}\n\
    #elif defined(__AVX2__)\ninline constexpr int lane_count=16;\nusing Vec=__m256i;\n\
    inline Vec fill(Z x) {return _mm256_set1_epi16(short(x));}\ninline Vec load(const\
    \ Z* x){return _mm256_loadu_si256(reinterpret_cast<const Vec*>(x));}\ninline void\
    \ store(Z* x,Vec v){_mm256_storeu_si256(reinterpret_cast<Vec*>(x),v);}\ninline\
    \ Vec add(Vec x,Vec y){return _mm256_add_epi16(x,y);}\ninline Vec minimum(Vec\
    \ x,Vec y){return _mm256_min_epi16(x,y);}\ninline Vec less(Vec x, Vec y) {\n \
    \   return _mm256_cmpgt_epi16(y,x);\n}\ninline bool any(Vec c){return _mm256_movemask_epi8(c)!=0;}\n\
    inline Vec allowed(Vec x){return x;}\ninline Vec both(Vec x,Vec y){return _mm256_and_si256(x,y);}\n\
    inline Vec blend(Vec x, Vec y, Vec mask){return _mm256_blendv_epi8(x,y,mask);}\n\
    inline Z mid(Vec x){return Z(_mm256_extract_epi16(x,7));}\n#elif defined(__SSE2__)\n\
    inline constexpr int lane_count=8;\nusing Vec=__m128i;\ninline Vec fill(Z x){return\
    \ _mm_set1_epi16(short(x));}\ninline Vec load(const Z* x){return _mm_loadu_si128(reinterpret_cast<const\
    \ Vec*>(x));}\ninline void store(Z* x,Vec v){_mm_storeu_si128(reinterpret_cast<Vec*>(x),v);}\n\
    inline Vec add(Vec x,Vec y){return _mm_add_epi16(x,y);}\ninline Vec less(Vec x,Vec\
    \ y){\n    return _mm_cmpgt_epi16(y,x);\n}\ninline bool any(Vec c){return _mm_movemask_epi8(c)!=0;}\n\
    inline Vec allowed(Vec x){return x;}\ninline Vec both(Vec x,Vec y){return _mm_and_si128(x,y);}\n\
    inline Vec blend(Vec x,Vec y,Vec mask){return _mm_or_si128(_mm_and_si128(mask,y),_mm_andnot_si128(mask,x));}\n\
    inline Vec minimum(Vec x,Vec y){return _mm_min_epi16(x,y);}\ninline Z mid(Vec\
    \ x){return Z(_mm_cvtsi128_si32(_mm_srli_si128(x,4)));}\n#endif\n\n// The input\
    \ scores are residuals (already nonnegative), and b is reversed.\n// init(k) returns\
    \ {certified, feasible upper score}; an unknown upper bound\n// may be UINT32_MAX.\
    \ A hint within a preceding winner's block need not win.\n// It only chooses a\
    \ real pair to test; all pruning depends on exact bounds.\ntemplate<class Init>\n\
    std::vector<std::uint32_t> product(const std::vector<std::uint32_t>& a,\n    \
    \                               const std::vector<std::uint32_t>& rb, Init init,\n\
    \                                   std::size_t minimum_side=8192, TreeBudget*\
    \ budget=nullptr) {\n    const auto shorter=std::min(a.size(),rb.size()),longer=std::max(a.size(),rb.size());\n\
    \    if(shorter<std::max<std::size_t>(16,minimum_side)||longer>1'000'000||longer>8*shorter)return\
    \ {};\n    constexpr int W=lane_count, B=16, base=4;\n    const int n=int(a.size()),m=int(rb.size()),len=n+(m-1);\n\
    \    const auto am=*std::max_element(a.begin(),a.end()),bm=*std::max_element(rb.begin(),rb.end());\n\
    \    if(std::uint64_t(am)+bm>=inf) return {};\n    // Keep the low-band shortcuts\
    \ dominant when they already cover most\n    // outputs; an inexact sampling estimate\
    \ may only decline the fast path.\n    int certified=0;\n    for(int i=0;i<64;++i)\
    \ certified+=init(int(std::int64_t(i)*(len-1)/63)).first;\n    if(certified>=48)\
    \ return {};\n    const std::vector<Z> a0(a.begin(),a.end()), b0(rb.begin(),rb.end());\n\
    \    const int lv=int(std::bit_width(unsigned(std::min(n,m))))-base;\n    std::vector<std::vector<Z>>\
    \ amin(lv),bmin(lv);\n    amin[0].resize(n/B); bmin[0].resize(m-B+1);\n    std::vector<Z>\
    \ prefix(m);\n    for(int i=0;i<n/B;++i)amin[0][i]=*std::min_element(a0.begin()+i*B,a0.begin()+(i+1)*B);\n\
    \    Z u=inf;\n    for(int j=0;j<m;++j) {\n        if(j%B==0)u=inf;\n        prefix[j]=u=std::min(u,b0[j]);\n\
    \    }\n    for(int j=m-1;j>=0;--j) {\n        if(j==m-1||(j+1)%B==0)u=inf;\n\
    \        u=std::min(u,b0[j]);\n        if(j<=m-B)bmin[0][j]=std::min(u,prefix[j+B-1]);\n\
    \    }\n    for(int d=1;d<lv;++d) {\n        const int h=B<<(d-1),D=2*h;\n   \
    \     amin[d].resize(n/D);bmin[d].resize(m-D+1);\n        for(int i=0;i<n/D;++i)amin[d][i]=std::min(amin[d-1][i*2],amin[d-1][i*2+1]);\n\
    \        for(int j=0;j<=m-D;++j)bmin[d][j]=std::min(bmin[d-1][j],bmin[d-1][j+h]);\n\
    \    }\n\n    std::vector<std::uint32_t> out(len);\n    std::array<Z,W> best{},where{},need{};\n\
    \    for(int k=0;k<len;k+=W){\n        const int K=std::min(W,len-k);\n      \
    \  // Lane q is output k+K-1-q. Thus b0[rr+i+q] is contiguous by lane.\n     \
    \   const int rr=m-K-k;\n        const int L=std::max(0,-rr),R=std::min(n,k+1);\n\
    \        int unresolved=0;\n        for(int q=0;q<K;++q){\n            const auto\
    \ [known,upper]=init(k+K-1-q);\n            need[q]=known?Z(0):std::numeric_limits<Z>::max();\n\
    \            best[q]=Z(std::min(upper,std::uint32_t(inf)));\n            if(known)\
    \ continue;\n            ++unresolved;\n            const int d=rr+q,l=std::max(0,-d),r=std::min(n,m-d);\n\
    \            const auto direct=[&](int i){\n                const Z v=Z(a0[i]+b0[d+i]);\n\
    \                if(v<best[q]){best[q]=v;where[q]=Z(i/B);}\n            };\n \
    \           const int hint=std::clamp(int(where[q])*B+B/2,l,r-1);\n          \
    \  direct(hint);direct(std::min(r-1,hint+W));direct(l);direct(r-1);\n        \
    \    // Only these O(W) pairs lie outside the common feasible interval.\n    \
    \        for(int i=l;i<std::min(L,r);++i)direct(i);\n            for(int i=std::max(R,L);i<r;++i)direct(i);\n\
    \            if(K!=W)\n                for(int i=std::max(L,l);i<std::min(R,r);++i)direct(i);\n\
    \        }\n        if(K==W && unresolved && L<R){\n            unsigned expanded=0;\n\
    \            Vec vv=load(best.data()),pp=load(where.data());\n            const\
    \ auto live=allowed(load(need.data()));\n            const auto lower=[&](int\
    \ d,int i){\n                return add(fill(amin[d][i>>(base+d)]),load(bmin[d].data()+(rr+i)));\n\
    \            };\n            const auto search=[&](auto&& self,int d,int i,Vec\
    \ lb)->void{\n                if(!any(both(less(lb,vv),live)))return;\n      \
    \          ++expanded;\n                if(!d){\n                    Vec now=vv;\n\
    \                    for(int j=i;j<i+B;++j)\n                        now=minimum(now,add(fill(a0[j]),load(b0.data()+(rr+j))));\n\
    \                    pp=blend(pp,fill(Z(i/B)),less(now,vv));\n               \
    \     vv=now;\n                }else{\n                    const int h=i+(B<<(d-1));\n\
    \                    const Vec x=lower(d-1,i),y=lower(d-1,h);\n              \
    \      if(mid(x)<=mid(y)){self(self,d-1,i,x);self(self,d-1,h,y);}\n          \
    \          else {self(self,d-1,h,y);self(self,d-1,i,x);}\n                }\n\
    \            };\n            const auto thin=[&](int i){\n                const\
    \ auto t=add(fill(a0[i]),load(b0.data()+(rr+i)));\n                const auto\
    \ c=less(t,vv);\n                vv=blend(vv,t,c);pp=blend(pp,fill(Z(i/B)),c);\n\
    \            };\n            int i=L;\n            for(;i<R&&(i%B);++i)thin(i);\n\
    \            while(R-i>=B){\n                const int lg=int(std::bit_width(unsigned(R-i)))-1;\n\
    \                const int align=i?int(std::countr_zero(unsigned(i))):lg;\n  \
    \              const int d=std::min(align,lg)-base;\n                search(search,d,i,lower(d,i));\n\
    \                i+=B<<d;\n            }\n            for(;i<R;++i)thin(i);\n\
    \            store(best.data(),vv);store(where.data(),pp);\n            if(budget)budget->charge(expanded);\n\
    \        }\n        for(int q=0;q<K;++q)out[k+K-1-q]=best[q];\n    }\n    return\
    \ out;\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::packed_search\n\
    #endif // defined(__SSE2__)\n"
  dependsOn:
  - fast/convolution/detail/BoundedMonotoneWork.hpp
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotonePackedSearch.hpp
  requiredBy:
  - tests/bounded_monotone_packed_search.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - fast/convolution/BoundedMonotoneMinPlus.hpp
  - benchmarks/bounded_monotone_periods.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_paper.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  timestamp: '2026-12-23 21:24:55+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotonePackedSearch.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotonePackedSearch.hpp
- /library/fast/convolution/detail/BoundedMonotonePackedSearch.hpp.html
title: fast/convolution/detail/BoundedMonotonePackedSearch.hpp
---
