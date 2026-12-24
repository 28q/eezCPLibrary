---
data:
  _extendedDependsOn: []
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
    path: fast/convolution/detail/BoundedMonotonePaper.hpp
    title: fast/convolution/detail/BoundedMonotonePaper.hpp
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
    path: tests/bounded_monotone_paper_tiles.cpp
    title: tests/bounded_monotone_paper_tiles.cpp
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
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneRefineTiles.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <utility>\n#include <bit>\n#include\
    \ <cstdint>\n#include <limits>\n#include <vector>\n#if !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\
    \ && (defined(__x86_64__) || defined(__i386__)) && (defined(__GNUC__) || defined(__clang__))\n\
    # include <immintrin.h>\n# define EEZ_MONOTONE_TILE_AVX2\n#endif\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail\
    \ {\nusing U=std::uint64_t; using V=std::vector<U>; using I=__int128_t;\nconstexpr\
    \ int B=32, W=16;\nusing Kernel=void(*)(const int*,const int*,int*,int,int,int);\n\
    inline void portable(const int* a,const int* b,int* best,int k,int lo,int hi)\
    \ {\n    for(int i=lo;i<hi;++i) {\n        const int x=a[i];const int* row=b+(k-i);\n\
    \        for(int t=0;t<B;++t) best[t]=std::min(best[t],x+row[t]);\n    }\n}\n\
    #ifdef EEZ_MONOTONE_TILE_AVX2\n__attribute__((target(\"avx2\"))) inline void avx2(const\
    \ int* a,const int* b,int* best,\n                                           \
    \     int k,int lo,int hi) {\n    __m256i c[4];\n    for(int j=0;j<4;++j)c[j]=_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(best+8*j));\n    for(int i=lo;i<hi;++i) {\n        const __m256i x=_mm256_set1_epi32(a[i]);\
    \ const int* row=b+(k-i);\n        for(int j=0;j<4;++j) c[j]=_mm256_min_epi32(c[j],_mm256_add_epi32(x,\n\
    \            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(row+8*j))));\n\
    \    }\n    for(int j=0;j<4;++j)_mm256_storeu_si256(reinterpret_cast<__m256i*>(best+8*j),c[j]);\n\
    }\n#endif\ninline Kernel kernel() {\n#ifdef EEZ_MONOTONE_TILE_AVX2\n    return\
    \ __builtin_cpu_supports(\"avx2\")?avx2:portable;\n#else\n    return portable;\n\
    #endif\n}\n// Pair i+j=k. Apply the same rational affine slope to both operands\
    \ so all\n// comparisons reduce to exact int32 min/add operations. Refuse wide\
    \ instances\n// rather than narrowing them. The sentinel plus any stored residual\
    \ fits int.\ninline V run(const V& a,const V& b,const V& prev,U work,Kernel update=kernel(),U\
    \ step=2) {\n    constexpr int sentinel=(1<<30)-1; // larger than every feasible\
    \ residual sum\n    if(std::min(a.size(),b.size())<W||step<2||step>1024)return\
    \ {};\n    const int n=int(a.size()),m=int(b.size()),L=int(prev.size());\n   \
    \ // Leave room for padded leaf addresses and block arithmetic.\n    if(n>(1<<30)||std::max({n,m,L})>std::numeric_limits<int>::max()-4*B)return\
    \ {};\n    const auto slope=[&](U scale) {\n        // Median of interior secants\
    \ ignores isolated jumps at the end(s).\n        std::array<I,32> slopes{};int\
    \ at=0;\n        for(const V* v:{&a,&b})for(int t=0;t<16;++t) {\n            const\
    \ std::size_t i=std::size_t(t)*(v->size()-1)/16;\n            const std::size_t\
    \ j=std::size_t(t+1)*(v->size()-1)/16;\n            const auto width=j-i;\n  \
    \          if(width)slopes[at++]=(I((*v)[j]-(*v)[i])*scale+width/2)/width;\n \
    \       }\n        std::sort(slopes.begin(),slopes.begin()+at);\n        return\
    \ (slopes[(at-1)/2]+slopes[at/2])/2;\n    };\n    std::vector<int> x(n),pad(std::size_t(m)+2*B,sentinel);\
    \ int* y=pad.data()+B;\n    U Q=128; I p=0,offset=0;\n    for(;;Q/=8) {\n    \
    \    if(!Q)return {};\n        p=slope(Q);\n        const auto transform=[&](const\
    \ V& v,int* output,I& translate)->I {\n            I mn=0,mx=0;\n            for(std::size_t\
    \ i=0;i<v.size();++i) {const I z=I(Q)*v[i]-p*i;\n                mn=std::min(mn,z);mx=std::max(mx,z);}\n\
    \            translate=mn;\n            if(mx-mn<=sentinel-1024)for(std::size_t\
    \ i=0;i<v.size();++i)\n                output[i]=int(I(Q)*v[i]-p*i-mn);\n    \
    \        return mx-mn;\n        };\n        I ax,by;const I wx=transform(a,x.data(),ax),wy=transform(b,y,by);\n\
    \        if(wx+wy<=sentinel-1024){offset=ax+by;break;}\n    }\n    const int na=(n+W-1)/W,nb=(m+W-1)/W,sz=int(std::bit_ceil(unsigned(na)));\n\
    \    std::vector<int> tree(2*sz,sentinel);\n    for(int i=0;i<n;++i)tree[sz+i/W]=std::min(tree[sz+i/W],x[i]);\n\
    \    for(int i=sz;i-->1;) tree[i]=std::min(tree[2*i],tree[2*i+1]);\n    std::vector<std::vector<int>>\
    \ tab(1,std::vector<int>(nb,sentinel));\n    for(int i=0;i<m;++i)tab[0][i/W]=std::min(tab[0][i/W],y[i]);\n\
    \    for(int h=1;h<=nb/2;h*=2) {\n        const auto& last=tab.back();auto next=std::vector<int>(nb-2*h+1);\n\
    \        for(int i=0;i<int(next.size());++i)next[i]=std::min(last[i],last[i+h]);\n\
    \        tab.push_back(std::move(next));\n    }\n    const auto lower_b=[&](int\
    \ l,int r) {\n        // Expanding to covering W-aligned cells only weakens the\
    \ bound.\n        l=std::max(0,l)/W;r=std::min(m-1,r)/W;\n        int s=std::bit_width(unsigned(r-l+1))-1;\n\
    \        return std::min(tab[s][l],tab[s][r-(1<<s)+1]);\n    };\n    const int\
    \ xa=int(std::min_element(x.begin(),x.end())-x.begin());\n    const int ya=int(std::min_element(y,y+m)-y);\n\
    \    V out(L);\n    for(int k=0;k<L;k+=B) {\n        const int count=std::min(B,L-k);\n\
    \        int best[B],floor[B];\n        for(int t=0;t<count;++t) {\n         \
    \   // Each operand's discarded part lies in [0,step-1].\n            // Thus\
    \ step*prev .. step*prev+2*(step-1) brackets the true\n            // optimum,\
    \ even when neither endpoint is attained.\n            const int kt=k+t;\n   \
    \         floor[t]=int(I(step*Q)*prev[kt]-p*kt-offset);\n            best[t]=floor[t]+int(2*(step-1)*Q);\n\
    \            const int l=std::max(0,kt-m+1),r=std::min(kt,n-1);\n            const\
    \ auto try_i=[&](int i){best[t]=std::min(best[t],x[i]+y[kt-i]);};\n          \
    \  try_i(l);try_i(r);try_i(std::clamp(xa,l,r));try_i(std::clamp(kt-ya,l,r));\n\
    \            if(step>2)for(int h=1;h<8;++h)try_i(l+int((std::int64_t(r-l)*h)/8));\n\
    \        }\n        for(int t=count;t<B;++t)floor[t]=best[t]=-(1<<29);\n     \
    \   const auto threshold=[&]() {\n            int z=-(1<<29);\n            for(int\
    \ t=0;t<B;++t)if(best[t]>floor[t])z=std::max(z,best[t]);\n            return z;\n\
    \        };\n        int lim=threshold();\n        const int il=std::max(0,k-m+1),ir=std::min(n,k+count);\n\
    \        const auto visit=[&](auto&& self,int node,int l,int r)->bool {\n    \
    \        if(!work)return false;\n            --work;\n            if(lim==-(1<<29)||l>=ir||r<=il)return\
    \ true;\n            const int l0=std::max(l,il),r0=std::min(r,ir);\n        \
    \    if(tree[node]+lower_b(k-(r0-1),k+count-1-l0)>=lim)return true;\n        \
    \    if(r-l==W) {\n                const U rows=U(r0-l0);if(rows>work)return false;\n\
    \                work-=rows;update(x.data(),y,best,k,l0,r0);lim=threshold();return\
    \ true;\n            }\n            const int mid=l+(r-l)/2;\n            // Smaller\
    \ first (an inexpensive witness search, never a prune).\n            if(tree[2*node]<=tree[2*node+1])\n\
    \                return self(self,2*node,l,mid)&&self(self,2*node+1,mid,r);\n\
    \            return self(self,2*node+1,mid,r)&&self(self,2*node,l,mid);\n    \
    \    };\n        if(!visit(visit,1,0,sz*W))return {};\n        for(int t=0;t<count;++t)out[k+t]=step*prev[k+t]+U(best[t]-floor[t])/Q;\n\
    \    }\n    return out;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail\n\
    #ifdef EEZ_MONOTONE_TILE_AVX2\n# undef EEZ_MONOTONE_TILE_AVX2\n#endif\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <utility>\n#include <bit>\n#include\
    \ <cstdint>\n#include <limits>\n#include <vector>\n#if !defined(EEZ_BOUNDED_MINPLUS_DISABLE_SIMD)\
    \ && (defined(__x86_64__) || defined(__i386__)) && (defined(__GNUC__) || defined(__clang__))\n\
    # include <immintrin.h>\n# define EEZ_MONOTONE_TILE_AVX2\n#endif\nnamespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail\
    \ {\nusing U=std::uint64_t; using V=std::vector<U>; using I=__int128_t;\nconstexpr\
    \ int B=32, W=16;\nusing Kernel=void(*)(const int*,const int*,int*,int,int,int);\n\
    inline void portable(const int* a,const int* b,int* best,int k,int lo,int hi)\
    \ {\n    for(int i=lo;i<hi;++i) {\n        const int x=a[i];const int* row=b+(k-i);\n\
    \        for(int t=0;t<B;++t) best[t]=std::min(best[t],x+row[t]);\n    }\n}\n\
    #ifdef EEZ_MONOTONE_TILE_AVX2\n__attribute__((target(\"avx2\"))) inline void avx2(const\
    \ int* a,const int* b,int* best,\n                                           \
    \     int k,int lo,int hi) {\n    __m256i c[4];\n    for(int j=0;j<4;++j)c[j]=_mm256_loadu_si256(reinterpret_cast<const\
    \ __m256i*>(best+8*j));\n    for(int i=lo;i<hi;++i) {\n        const __m256i x=_mm256_set1_epi32(a[i]);\
    \ const int* row=b+(k-i);\n        for(int j=0;j<4;++j) c[j]=_mm256_min_epi32(c[j],_mm256_add_epi32(x,\n\
    \            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(row+8*j))));\n\
    \    }\n    for(int j=0;j<4;++j)_mm256_storeu_si256(reinterpret_cast<__m256i*>(best+8*j),c[j]);\n\
    }\n#endif\ninline Kernel kernel() {\n#ifdef EEZ_MONOTONE_TILE_AVX2\n    return\
    \ __builtin_cpu_supports(\"avx2\")?avx2:portable;\n#else\n    return portable;\n\
    #endif\n}\n// Pair i+j=k. Apply the same rational affine slope to both operands\
    \ so all\n// comparisons reduce to exact int32 min/add operations. Refuse wide\
    \ instances\n// rather than narrowing them. The sentinel plus any stored residual\
    \ fits int.\ninline V run(const V& a,const V& b,const V& prev,U work,Kernel update=kernel(),U\
    \ step=2) {\n    constexpr int sentinel=(1<<30)-1; // larger than every feasible\
    \ residual sum\n    if(std::min(a.size(),b.size())<W||step<2||step>1024)return\
    \ {};\n    const int n=int(a.size()),m=int(b.size()),L=int(prev.size());\n   \
    \ // Leave room for padded leaf addresses and block arithmetic.\n    if(n>(1<<30)||std::max({n,m,L})>std::numeric_limits<int>::max()-4*B)return\
    \ {};\n    const auto slope=[&](U scale) {\n        // Median of interior secants\
    \ ignores isolated jumps at the end(s).\n        std::array<I,32> slopes{};int\
    \ at=0;\n        for(const V* v:{&a,&b})for(int t=0;t<16;++t) {\n            const\
    \ std::size_t i=std::size_t(t)*(v->size()-1)/16;\n            const std::size_t\
    \ j=std::size_t(t+1)*(v->size()-1)/16;\n            const auto width=j-i;\n  \
    \          if(width)slopes[at++]=(I((*v)[j]-(*v)[i])*scale+width/2)/width;\n \
    \       }\n        std::sort(slopes.begin(),slopes.begin()+at);\n        return\
    \ (slopes[(at-1)/2]+slopes[at/2])/2;\n    };\n    std::vector<int> x(n),pad(std::size_t(m)+2*B,sentinel);\
    \ int* y=pad.data()+B;\n    U Q=128; I p=0,offset=0;\n    for(;;Q/=8) {\n    \
    \    if(!Q)return {};\n        p=slope(Q);\n        const auto transform=[&](const\
    \ V& v,int* output,I& translate)->I {\n            I mn=0,mx=0;\n            for(std::size_t\
    \ i=0;i<v.size();++i) {const I z=I(Q)*v[i]-p*i;\n                mn=std::min(mn,z);mx=std::max(mx,z);}\n\
    \            translate=mn;\n            if(mx-mn<=sentinel-1024)for(std::size_t\
    \ i=0;i<v.size();++i)\n                output[i]=int(I(Q)*v[i]-p*i-mn);\n    \
    \        return mx-mn;\n        };\n        I ax,by;const I wx=transform(a,x.data(),ax),wy=transform(b,y,by);\n\
    \        if(wx+wy<=sentinel-1024){offset=ax+by;break;}\n    }\n    const int na=(n+W-1)/W,nb=(m+W-1)/W,sz=int(std::bit_ceil(unsigned(na)));\n\
    \    std::vector<int> tree(2*sz,sentinel);\n    for(int i=0;i<n;++i)tree[sz+i/W]=std::min(tree[sz+i/W],x[i]);\n\
    \    for(int i=sz;i-->1;) tree[i]=std::min(tree[2*i],tree[2*i+1]);\n    std::vector<std::vector<int>>\
    \ tab(1,std::vector<int>(nb,sentinel));\n    for(int i=0;i<m;++i)tab[0][i/W]=std::min(tab[0][i/W],y[i]);\n\
    \    for(int h=1;h<=nb/2;h*=2) {\n        const auto& last=tab.back();auto next=std::vector<int>(nb-2*h+1);\n\
    \        for(int i=0;i<int(next.size());++i)next[i]=std::min(last[i],last[i+h]);\n\
    \        tab.push_back(std::move(next));\n    }\n    const auto lower_b=[&](int\
    \ l,int r) {\n        // Expanding to covering W-aligned cells only weakens the\
    \ bound.\n        l=std::max(0,l)/W;r=std::min(m-1,r)/W;\n        int s=std::bit_width(unsigned(r-l+1))-1;\n\
    \        return std::min(tab[s][l],tab[s][r-(1<<s)+1]);\n    };\n    const int\
    \ xa=int(std::min_element(x.begin(),x.end())-x.begin());\n    const int ya=int(std::min_element(y,y+m)-y);\n\
    \    V out(L);\n    for(int k=0;k<L;k+=B) {\n        const int count=std::min(B,L-k);\n\
    \        int best[B],floor[B];\n        for(int t=0;t<count;++t) {\n         \
    \   // Each operand's discarded part lies in [0,step-1].\n            // Thus\
    \ step*prev .. step*prev+2*(step-1) brackets the true\n            // optimum,\
    \ even when neither endpoint is attained.\n            const int kt=k+t;\n   \
    \         floor[t]=int(I(step*Q)*prev[kt]-p*kt-offset);\n            best[t]=floor[t]+int(2*(step-1)*Q);\n\
    \            const int l=std::max(0,kt-m+1),r=std::min(kt,n-1);\n            const\
    \ auto try_i=[&](int i){best[t]=std::min(best[t],x[i]+y[kt-i]);};\n          \
    \  try_i(l);try_i(r);try_i(std::clamp(xa,l,r));try_i(std::clamp(kt-ya,l,r));\n\
    \            if(step>2)for(int h=1;h<8;++h)try_i(l+int((std::int64_t(r-l)*h)/8));\n\
    \        }\n        for(int t=count;t<B;++t)floor[t]=best[t]=-(1<<29);\n     \
    \   const auto threshold=[&]() {\n            int z=-(1<<29);\n            for(int\
    \ t=0;t<B;++t)if(best[t]>floor[t])z=std::max(z,best[t]);\n            return z;\n\
    \        };\n        int lim=threshold();\n        const int il=std::max(0,k-m+1),ir=std::min(n,k+count);\n\
    \        const auto visit=[&](auto&& self,int node,int l,int r)->bool {\n    \
    \        if(!work)return false;\n            --work;\n            if(lim==-(1<<29)||l>=ir||r<=il)return\
    \ true;\n            const int l0=std::max(l,il),r0=std::min(r,ir);\n        \
    \    if(tree[node]+lower_b(k-(r0-1),k+count-1-l0)>=lim)return true;\n        \
    \    if(r-l==W) {\n                const U rows=U(r0-l0);if(rows>work)return false;\n\
    \                work-=rows;update(x.data(),y,best,k,l0,r0);lim=threshold();return\
    \ true;\n            }\n            const int mid=l+(r-l)/2;\n            // Smaller\
    \ first (an inexpensive witness search, never a prune).\n            if(tree[2*node]<=tree[2*node+1])\n\
    \                return self(self,2*node,l,mid)&&self(self,2*node+1,mid,r);\n\
    \            return self(self,2*node+1,mid,r)&&self(self,2*node,l,mid);\n    \
    \    };\n        if(!visit(visit,1,0,sz*W))return {};\n        for(int t=0;t<count;++t)out[k+t]=step*prev[k+t]+U(best[t]-floor[t])/Q;\n\
    \    }\n    return out;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::paper_minplus::tile_detail\n\
    #ifdef EEZ_MONOTONE_TILE_AVX2\n# undef EEZ_MONOTONE_TILE_AVX2\n#endif\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
  requiredBy:
  - tests/bounded_monotone_packed_search.cpp
  - tests/bounded_monotone_paper_tiles.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - fast/convolution/detail/BoundedMonotonePaper.hpp
  - fast/convolution/BoundedMonotoneMinPlus.hpp
  - benchmarks/bounded_monotone_periods.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_paper.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  timestamp: '2026-12-23 22:44:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
- /library/fast/convolution/detail/BoundedMonotoneRefineTiles.hpp.html
title: fast/convolution/detail/BoundedMonotoneRefineTiles.hpp
---
