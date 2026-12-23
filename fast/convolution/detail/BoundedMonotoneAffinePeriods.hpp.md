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
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <span>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::affine_periods\
    \ {\nusing I=__int128_t;\nusing u64=std::uint64_t;\nusing Span=std::span<const\
    \ std::int64_t>;\ninline constexpr I inf=I(1)<<110;\n\nstruct Period { int step;\
    \ I rise; };\n\n// A d-period of the 2*cap prefix also leaves its shortest p-period\
    \ block\n// invariant under cycle shift d: x[i+d]==x[i] for all i<p. Therefore\
    \ gcd(p,d)\n// would itself be a prefix period, so p divides d. If the repeating\n\
    // p-pattern fails later, every candidate d<=cap fails.\ninline Period detect(Span\
    \ x,int cap) {\n    const int n=int(x.size()),len=n-1, sample=int(std::min<std::int64_t>(len,2LL*cap));\n\
    \    if(sample<=0)return {n,0};\n    const auto value=[&](int i){return u64(x[i+1])-u64(x[i]);};\n\
    \    // A short prefix of the differences must reappear at the true period.\n\
    \    // Reject generic inputs without allocation when no shift can match.\n  \
    \  constexpr int probe=8;\n    if(std::int64_t(cap)+probe<=len) {\n        std::array<u64,probe>\
    \ initial{};\n        for(int i=0;i<probe;++i)initial[i]=value(i);\n        bool\
    \ possible=false;\n        for(int d=1;d<=cap && !possible;++d) {\n          \
    \  int i=0;\n            while(i<probe && initial[i]==value(i+d))++i;\n      \
    \      possible=i==probe;\n        }\n        if(!possible)return {n,0};\n   \
    \ }\n    std::vector<int> pi(sample);\n    for(int i=1;i<sample;++i) {\n     \
    \   const u64 v=value(i);\n        int j=pi[i-1];\n        while(j && v!=value(j))j=pi[j-1];\n\
    \        pi[i]=j+int(v==value(j));\n    }\n    const int p=sample-pi.back();\n\
    \    if(p>cap)return {n,0};\n    for(int i=sample;i<len;++i)\n        if(value(i)!=value(i-p))return\
    \ {n,0};\n    return {p,I(x[p])-x[0]};\n}\n\nenum class Middle { none, cyclic,\
    \ sliding };\nstruct Plan { Period a,b; int modulus; Middle method; u64 work;\
    \ };\ninline Plan plan(Span a,Span b,u64 budget,int cap) {\n    const int n=int(a.size()),m=int(b.size());\n\
    \    if(!n || !m || n>m)return {};\n    const auto pa=detect(a,cap),pb=detect(b,cap);\n\
    \    const int p=pa.step,q=pb.step,mid=m-n-1;\n    if(p==n && q==m)return {};\n\
    \    const auto prefix=2*u64(p)*std::min(q,n);\n    if(prefix>budget)return {};\n\
    \    Plan out{pa,pb,0,Middle::none,prefix};\n    if(mid<=0)return out;\n    const\
    \ int g=std::gcd(p,q);\n    const bool covered_common=p<n && q<m && pa.rise*q==pb.rise*p\
    \ && u64(p/g)*q<=u64(n);\n    const int mod=covered_common?g:q;\n    const auto\
    \ cyclic=q<m?u64(std::min(n,mod))*mod:std::numeric_limits<u64>::max();\n    const\
    \ auto sliding=p<n?u64(p)*mid+2*u64(m):std::numeric_limits<u64>::max();\n    if(std::min(cyclic,sliding)>budget-prefix)return\
    \ {};\n    if(cyclic<=sliding) {\n        out.modulus=mod;out.method=Middle::cyclic;out.work+=cyclic;\n\
    \    } else {\n        out.method=Middle::sliding;out.work+=sliding;\n    }\n\
    \    return out;\n}\n\ninline void prefix(Span a,Span b,Period p,Period q,std::span<I>\
    \ z,bool rev) {\n    const int n=int(a.size()),m=int(b.size()),l=int(z.size());\n\
    \    // Every prefix diagonal k<n is unbounded above in each operand.\n    //\
    \ An index >= its step can be reduced once with the known rise;\n    // either\
    \ the remaining pair lies in the base rectangle or one term\n    // of this recurrence\
    \ is tight.\n    const auto ax=[&](int i){return a[rev?n-1-i:i];};\n    const\
    \ auto bx=[&](int i){return b[rev?m-1-i:i];};\n    const auto y=[&](int k)->I&{return\
    \ z[rev?l-1-k:k];};\n    if(rev){p.rise=-p.rise;q.rise=-q.rise;}\n    for(int\
    \ k=0;k<n;++k)y(k)=inf;\n    for(int i=0;i<p.step;++i) {\n        const auto v=I(ax(i));\n\
    \        const int stop=std::min(q.step,n-i);\n        for(int j=0;j<stop;++j)y(i+j)=std::min(y(i+j),v+bx(j));\n\
    \    }\n    for(int k=std::min(p.step,q.step);k<n;++k) {\n        I best=y(k);\n\
    \        if(k>=p.step)best=std::min(best,y(k-p.step)+p.rise);\n        if(k>=q.step)best=std::min(best,y(k-q.step)+q.rise);\n\
    \        y(k)=best;\n    }\n}\n\ninline std::vector<I> sliding_residue(std::span<const\
    \ I> x,int p,int w) {\n    const int m=int(x.size());\n    std::vector<I> low(m);\n\
    \    std::vector<int> que((m-1)/p+1);\n    const auto memory=std::int64_t(p)*w;\n\
    \    for(int r=0;r<p;++r) {\n        int head=0,tail=0;\n        for(std::int64_t\
    \ j=r;j<m;j+=p) {\n            while(head!=tail && que[head]<=j-memory)++head;\n\
    \            while(head!=tail && x[que[tail-1]]>=x[std::size_t(j)])--tail;\n \
    \           que[tail++]=int(j);\n            low[std::size_t(j)]=x[que[head]];\n\
    \        }\n    }\n    return low;\n}\n\n// Nondecreasing signed-64 inputs and\
    \ <=INT_MAX output length, as already\n// enforced by the public wrapper. There\
    \ is no infinity input or output.\ninline std::vector<I> product(Span a,Span b,u64\
    \ budget,int cap=4096) {\n    if(a.size()>b.size())std::swap(a,b);\n    const\
    \ int n=int(a.size()),m=int(b.size());\n    const auto pl=plan(a,b,budget,cap);\n\
    \    if(!pl.a.step)return {};\n    std::vector<I> z(n+(m-1));\n    prefix(a,b,pl.a,pl.b,z,false);\n\
    \    prefix(a,b,pl.a,pl.b,z,true);\n    if(pl.method==Middle::cyclic) {\n    \
    \    // In the middle all A positions are feasible. Remove the longer\n      \
    \  // operand's slope with exact integer scaling, then compress A phases\n   \
    \     // and perform one cyclic min-plus of the now-periodic B phases.\n     \
    \   const int q=pl.b.step,d=pl.modulus;\n        const I rise=pl.b.rise;\n   \
    \     std::vector<I> aa(d,inf),bb(d,inf),c(d,inf);\n        const int asize=d<q?pl.a.step:n;\n\
    \        for(int i=0;i<asize;++i)aa[i%d]=std::min(aa[i%d],I(a[i])*q-I(i)*rise);\n\
    \        for(int i=0;i<q;++i)bb[i%d]=std::min(bb[i%d],I(b[i])*q-I(i)*rise);\n\
    \        for(int i=0;i<std::min(n,d);++i) {\n            int k=i;\n          \
    \  for(int j=0;j<d;++j) {\n                c[k]=std::min(c[k],aa[i]+bb[j]);\n\
    \                if(++k==d)k=0;\n            }\n        }\n        for(int k=n;k<m-1;++k)z[k]=(c[k%d]+I(k)*rise)/q;\n\
    \    } else if(pl.method==Middle::sliding) {\n        // Instead remove the smaller\
    \ operand's slope. A phase r contributes\n        // A[r]+the sliding minimum\
    \ of the same residue of transformed B;\n        // the phase window lengths differ\
    \ by at most one.\n        const int p=pl.a.step,small=n/p,extra=n%p;\n      \
    \  const I rise=pl.a.rise;\n        std::vector<I> aphase(p),transformed(m);\n\
    \        for(int i=0;i<p;++i)aphase[i]=I(a[i])*p-I(i)*rise;\n        for(int j=0;j<m;++j)transformed[j]=I(b[j])*p-I(j)*rise;\n\
    \        const auto low=sliding_residue(transformed,p,small);\n        const auto\
    \ high=extra?sliding_residue(transformed,p,small+1):std::vector<I>{};\n      \
    \  for(int k=n;k<m-1;++k) {\n            I v=inf;\n            for(int i=0;i<extra;++i)v=std::min(v,aphase[i]+high[k-i]);\n\
    \            for(int i=extra;i<p;++i)v=std::min(v,aphase[i]+low[k-i]);\n     \
    \       z[k]=(v+I(k)*rise)/p;\n        }\n    }\n    return z;\n}\n} // namespace\
    \ eez::fast::bounded_monotone_min_plus_detail::affine_periods\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp.html\n\
    \n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <span>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::affine_periods\
    \ {\nusing I=__int128_t;\nusing u64=std::uint64_t;\nusing Span=std::span<const\
    \ std::int64_t>;\ninline constexpr I inf=I(1)<<110;\n\nstruct Period { int step;\
    \ I rise; };\n\n// A d-period of the 2*cap prefix also leaves its shortest p-period\
    \ block\n// invariant under cycle shift d: x[i+d]==x[i] for all i<p. Therefore\
    \ gcd(p,d)\n// would itself be a prefix period, so p divides d. If the repeating\n\
    // p-pattern fails later, every candidate d<=cap fails.\ninline Period detect(Span\
    \ x,int cap) {\n    const int n=int(x.size()),len=n-1, sample=int(std::min<std::int64_t>(len,2LL*cap));\n\
    \    if(sample<=0)return {n,0};\n    const auto value=[&](int i){return u64(x[i+1])-u64(x[i]);};\n\
    \    // A short prefix of the differences must reappear at the true period.\n\
    \    // Reject generic inputs without allocation when no shift can match.\n  \
    \  constexpr int probe=8;\n    if(std::int64_t(cap)+probe<=len) {\n        std::array<u64,probe>\
    \ initial{};\n        for(int i=0;i<probe;++i)initial[i]=value(i);\n        bool\
    \ possible=false;\n        for(int d=1;d<=cap && !possible;++d) {\n          \
    \  int i=0;\n            while(i<probe && initial[i]==value(i+d))++i;\n      \
    \      possible=i==probe;\n        }\n        if(!possible)return {n,0};\n   \
    \ }\n    std::vector<int> pi(sample);\n    for(int i=1;i<sample;++i) {\n     \
    \   const u64 v=value(i);\n        int j=pi[i-1];\n        while(j && v!=value(j))j=pi[j-1];\n\
    \        pi[i]=j+int(v==value(j));\n    }\n    const int p=sample-pi.back();\n\
    \    if(p>cap)return {n,0};\n    for(int i=sample;i<len;++i)\n        if(value(i)!=value(i-p))return\
    \ {n,0};\n    return {p,I(x[p])-x[0]};\n}\n\nenum class Middle { none, cyclic,\
    \ sliding };\nstruct Plan { Period a,b; int modulus; Middle method; u64 work;\
    \ };\ninline Plan plan(Span a,Span b,u64 budget,int cap) {\n    const int n=int(a.size()),m=int(b.size());\n\
    \    if(!n || !m || n>m)return {};\n    const auto pa=detect(a,cap),pb=detect(b,cap);\n\
    \    const int p=pa.step,q=pb.step,mid=m-n-1;\n    if(p==n && q==m)return {};\n\
    \    const auto prefix=2*u64(p)*std::min(q,n);\n    if(prefix>budget)return {};\n\
    \    Plan out{pa,pb,0,Middle::none,prefix};\n    if(mid<=0)return out;\n    const\
    \ int g=std::gcd(p,q);\n    const bool covered_common=p<n && q<m && pa.rise*q==pb.rise*p\
    \ && u64(p/g)*q<=u64(n);\n    const int mod=covered_common?g:q;\n    const auto\
    \ cyclic=q<m?u64(std::min(n,mod))*mod:std::numeric_limits<u64>::max();\n    const\
    \ auto sliding=p<n?u64(p)*mid+2*u64(m):std::numeric_limits<u64>::max();\n    if(std::min(cyclic,sliding)>budget-prefix)return\
    \ {};\n    if(cyclic<=sliding) {\n        out.modulus=mod;out.method=Middle::cyclic;out.work+=cyclic;\n\
    \    } else {\n        out.method=Middle::sliding;out.work+=sliding;\n    }\n\
    \    return out;\n}\n\ninline void prefix(Span a,Span b,Period p,Period q,std::span<I>\
    \ z,bool rev) {\n    const int n=int(a.size()),m=int(b.size()),l=int(z.size());\n\
    \    // Every prefix diagonal k<n is unbounded above in each operand.\n    //\
    \ An index >= its step can be reduced once with the known rise;\n    // either\
    \ the remaining pair lies in the base rectangle or one term\n    // of this recurrence\
    \ is tight.\n    const auto ax=[&](int i){return a[rev?n-1-i:i];};\n    const\
    \ auto bx=[&](int i){return b[rev?m-1-i:i];};\n    const auto y=[&](int k)->I&{return\
    \ z[rev?l-1-k:k];};\n    if(rev){p.rise=-p.rise;q.rise=-q.rise;}\n    for(int\
    \ k=0;k<n;++k)y(k)=inf;\n    for(int i=0;i<p.step;++i) {\n        const auto v=I(ax(i));\n\
    \        const int stop=std::min(q.step,n-i);\n        for(int j=0;j<stop;++j)y(i+j)=std::min(y(i+j),v+bx(j));\n\
    \    }\n    for(int k=std::min(p.step,q.step);k<n;++k) {\n        I best=y(k);\n\
    \        if(k>=p.step)best=std::min(best,y(k-p.step)+p.rise);\n        if(k>=q.step)best=std::min(best,y(k-q.step)+q.rise);\n\
    \        y(k)=best;\n    }\n}\n\ninline std::vector<I> sliding_residue(std::span<const\
    \ I> x,int p,int w) {\n    const int m=int(x.size());\n    std::vector<I> low(m);\n\
    \    std::vector<int> que((m-1)/p+1);\n    const auto memory=std::int64_t(p)*w;\n\
    \    for(int r=0;r<p;++r) {\n        int head=0,tail=0;\n        for(std::int64_t\
    \ j=r;j<m;j+=p) {\n            while(head!=tail && que[head]<=j-memory)++head;\n\
    \            while(head!=tail && x[que[tail-1]]>=x[std::size_t(j)])--tail;\n \
    \           que[tail++]=int(j);\n            low[std::size_t(j)]=x[que[head]];\n\
    \        }\n    }\n    return low;\n}\n\n// Nondecreasing signed-64 inputs and\
    \ <=INT_MAX output length, as already\n// enforced by the public wrapper. There\
    \ is no infinity input or output.\ninline std::vector<I> product(Span a,Span b,u64\
    \ budget,int cap=4096) {\n    if(a.size()>b.size())std::swap(a,b);\n    const\
    \ int n=int(a.size()),m=int(b.size());\n    const auto pl=plan(a,b,budget,cap);\n\
    \    if(!pl.a.step)return {};\n    std::vector<I> z(n+(m-1));\n    prefix(a,b,pl.a,pl.b,z,false);\n\
    \    prefix(a,b,pl.a,pl.b,z,true);\n    if(pl.method==Middle::cyclic) {\n    \
    \    // In the middle all A positions are feasible. Remove the longer\n      \
    \  // operand's slope with exact integer scaling, then compress A phases\n   \
    \     // and perform one cyclic min-plus of the now-periodic B phases.\n     \
    \   const int q=pl.b.step,d=pl.modulus;\n        const I rise=pl.b.rise;\n   \
    \     std::vector<I> aa(d,inf),bb(d,inf),c(d,inf);\n        const int asize=d<q?pl.a.step:n;\n\
    \        for(int i=0;i<asize;++i)aa[i%d]=std::min(aa[i%d],I(a[i])*q-I(i)*rise);\n\
    \        for(int i=0;i<q;++i)bb[i%d]=std::min(bb[i%d],I(b[i])*q-I(i)*rise);\n\
    \        for(int i=0;i<std::min(n,d);++i) {\n            int k=i;\n          \
    \  for(int j=0;j<d;++j) {\n                c[k]=std::min(c[k],aa[i]+bb[j]);\n\
    \                if(++k==d)k=0;\n            }\n        }\n        for(int k=n;k<m-1;++k)z[k]=(c[k%d]+I(k)*rise)/q;\n\
    \    } else if(pl.method==Middle::sliding) {\n        // Instead remove the smaller\
    \ operand's slope. A phase r contributes\n        // A[r]+the sliding minimum\
    \ of the same residue of transformed B;\n        // the phase window lengths differ\
    \ by at most one.\n        const int p=pl.a.step,small=n/p,extra=n%p;\n      \
    \  const I rise=pl.a.rise;\n        std::vector<I> aphase(p),transformed(m);\n\
    \        for(int i=0;i<p;++i)aphase[i]=I(a[i])*p-I(i)*rise;\n        for(int j=0;j<m;++j)transformed[j]=I(b[j])*p-I(j)*rise;\n\
    \        const auto low=sliding_residue(transformed,p,small);\n        const auto\
    \ high=extra?sliding_residue(transformed,p,small+1):std::vector<I>{};\n      \
    \  for(int k=n;k<m-1;++k) {\n            I v=inf;\n            for(int i=0;i<extra;++i)v=std::min(v,aphase[i]+high[k-i]);\n\
    \            for(int i=extra;i<p;++i)v=std::min(v,aphase[i]+low[k-i]);\n     \
    \       z[k]=(v+I(k)*rise)/p;\n        }\n    }\n    return z;\n}\n} // namespace\
    \ eez::fast::bounded_monotone_min_plus_detail::affine_periods\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp
  requiredBy:
  - fast/convolution/BoundedMonotoneMinPlus.hpp
  - benchmarks/bounded_monotone_value_dual.cpp
  - benchmarks/bounded_monotone_one_width.cpp
  - benchmarks/bounded_monotone_sparse_curvature.cpp
  - benchmarks/bounded_monotone_structures.cpp
  - benchmarks/bounded_monotone_min_plus.cpp
  - benchmarks/bounded_monotone_paper.cpp
  - benchmarks/bounded_monotone_marginal.cpp
  - benchmarks/bounded_monotone_periods.cpp
  - tests/bounded_monotone_affine_periods.cpp
  - tests/bounded_monotone_low_runs.cpp
  - tests/bounded_monotone_value_dual.cpp
  - tests/bounded_monotone_affine_pieces.cpp
  - tests/bounded_monotone_sparse_curvature.cpp
  - tests/bounded_monotone_min_plus.cpp
  - tests/bounded_monotone_paper.cpp
  - tests/bounded_monotone_parity.cpp
  - tests/bounded_monotone_marginal.cpp
  - tests/bounded_monotone_packed_search.cpp
  timestamp: '2026-12-23 03:03:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp
- /library/fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp.html
title: fast/convolution/detail/BoundedMonotoneAffinePeriods.hpp
---
