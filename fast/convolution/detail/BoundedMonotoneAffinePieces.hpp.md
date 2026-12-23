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
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneAffinePieces.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneAffinePieces.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneAffinePieces.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneAffinePieces.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::affine_pieces\
    \ {\nusing I=__int128_t;\nusing Span=std::span<const std::int64_t>;\ninline constexpr\
    \ I inf=I(1)<<115;\nstruct Piece {int l,r; I slope;};\nstruct Line {I slope,intercept;};\n\
    \ninline std::vector<Piece> pieces(Span a,int cap){\n    const int n=int(a.size());\n\
    \    std::vector<Piece> out;\n    for(int at=0;at<n;){\n        const int l=at;\n\
    \        if(at+1==n){\n            out.push_back({at,at,0});\n            break;\n\
    \        }\n        const I d=I(a[at+1])-a[at];\n        at+=2;\n        while(at<n\
    \ && I(a[at])-a[at-1]==d)++at;\n        out.push_back({l,at-1,d});\n        if(int(out.size())>cap)return\
    \ {};\n    }\n    if(int(out.size())>cap)return {};\n    return out;\n}\n\ninline\
    \ bool plausible(Span a){\n    if(a.size()<3)return true;\n    int ok=0;\n   \
    \ for(int t=1;t<=64;++t){\n        const int i=1+int(std::int64_t(t)*(a.size()-3)/64);\n\
    \        ok+=I(a[i])-a[i-1]==I(a[i+1])-a[i];\n    }\n    return ok>=48;\n}\n\n\
    // Minimum affine segments on the implicit integer output coordinates.\nstruct\
    \ Envelope {\n    std::vector<int> slots;\n    std::vector<Line> lines{{0,0}};\n\
    \    explicit Envelope(int n):slots(4*std::size_t(n)){}\n    I at(int id,int x)const{return\
    \ lines[id].slope*x+lines[id].intercept;}\n    void insert(int u,int l,int r,int\
    \ id){\n        if(!slots[u]){slots[u]=id;return;}\n        const int m=l+(r-l)/2;\n\
    \        if(at(id,m)<at(slots[u],m))std::swap(id,slots[u]);\n        if(r-l<=1)return;\n\
    \        if(at(id,l)<at(slots[u],l))insert(2*u,l,m,id);\n        else if(at(id,r-1)<at(slots[u],r-1))insert(2*u+1,m,r,id);\n\
    \    }\n    void segment(int u,int l,int r,int ql,int qr,int id){\n        if(ql<=l\
    \ && r<=qr){insert(u,l,r,id);return;}\n        const int m=l+(r-l)/2;\n      \
    \  if(ql<m)segment(2*u,l,m,ql,qr,id);\n        if(m<qr)segment(2*u+1,m,r,ql,qr,id);\n\
    \    }\n    void add(int len,int l,int r,I slope,int anchor,I exact){\n      \
    \  if(l>=r)return;\n        const int id=int(lines.size());\n        lines.push_back({slope,exact-slope*anchor});\n\
    \        segment(1,0,len,l,r,id);\n    }\n    void emit(int u,int l,int r,std::vector<I>&\
    \ out)const{\n        if(slots[u]){\n            const I d=lines[slots[u]].slope;\n\
    \            I v=at(slots[u],l);\n            for(int i=l;i<r;++i,v+=d)out[i]=std::min(out[i],v);\n\
    \        }\n        if(r-l>1){\n            const int m=l+(r-l)/2;\n         \
    \   emit(2*u,l,m,out);emit(2*u+1,m,r,out);\n        }\n    }\n};\n\nstruct Statistics\
    \ {int a=0,b=0,segments=0;};\n\ninline std::vector<I> product(Span a,Span b,int\
    \ cap=60000,int floor=1024,bool sample=true,Statistics* stat=nullptr){\n    if(a.empty()||b.empty()||std::min(a.size(),b.size())<std::size_t(floor))return\
    \ {};\n    const int len=int(a.size()+b.size()-1);\n    if(len>2'000'000 || (sample\
    \ && (!plausible(a)||!plausible(b))))return {};\n    const int budget=std::min(cap,std::max(64,len/3));\n\
    \    auto p=pieces(a,budget);\n    if(p.empty())return {};\n    auto q=pieces(b,budget/int(p.size()));\n\
    \    if(q.empty())return {};\n    Envelope env(len);\n    env.lines.reserve(1+2*p.size()*q.size());\n\
    \    for(const auto& x:p)for(const auto& y:q){\n        const int l=x.l+y.l,r=x.r+y.r+1;\n\
    \        const I v=I(a[x.l])+b[y.l];\n        const bool a_first=x.slope<=y.slope;\n\
    \        const I lo=a_first?x.slope:y.slope,hi=a_first?y.slope:x.slope;\n    \
    \    // Allocate index increments to the cheaper slope first.\n        const int\
    \ t=l+(a_first?x.r-x.l:y.r-y.l);\n        if(lo==hi)env.add(len,l,r,lo,l,v);\n\
    \        else{\n            env.add(len,l,t+1,lo,l,v);\n            env.add(len,t+1,r,hi,t,v+lo*(t-l));\n\
    \        }\n    }\n    std::vector<I> out(len,inf);\n    env.emit(1,0,len,out);\n\
    \    if(stat)*stat={int(p.size()),int(q.size()),int(env.lines.size())-1};\n  \
    \  return out;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::affine_pieces\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneAffinePieces.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneAffinePieces.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::affine_pieces\
    \ {\nusing I=__int128_t;\nusing Span=std::span<const std::int64_t>;\ninline constexpr\
    \ I inf=I(1)<<115;\nstruct Piece {int l,r; I slope;};\nstruct Line {I slope,intercept;};\n\
    \ninline std::vector<Piece> pieces(Span a,int cap){\n    const int n=int(a.size());\n\
    \    std::vector<Piece> out;\n    for(int at=0;at<n;){\n        const int l=at;\n\
    \        if(at+1==n){\n            out.push_back({at,at,0});\n            break;\n\
    \        }\n        const I d=I(a[at+1])-a[at];\n        at+=2;\n        while(at<n\
    \ && I(a[at])-a[at-1]==d)++at;\n        out.push_back({l,at-1,d});\n        if(int(out.size())>cap)return\
    \ {};\n    }\n    if(int(out.size())>cap)return {};\n    return out;\n}\n\ninline\
    \ bool plausible(Span a){\n    if(a.size()<3)return true;\n    int ok=0;\n   \
    \ for(int t=1;t<=64;++t){\n        const int i=1+int(std::int64_t(t)*(a.size()-3)/64);\n\
    \        ok+=I(a[i])-a[i-1]==I(a[i+1])-a[i];\n    }\n    return ok>=48;\n}\n\n\
    // Minimum affine segments on the implicit integer output coordinates.\nstruct\
    \ Envelope {\n    std::vector<int> slots;\n    std::vector<Line> lines{{0,0}};\n\
    \    explicit Envelope(int n):slots(4*std::size_t(n)){}\n    I at(int id,int x)const{return\
    \ lines[id].slope*x+lines[id].intercept;}\n    void insert(int u,int l,int r,int\
    \ id){\n        if(!slots[u]){slots[u]=id;return;}\n        const int m=l+(r-l)/2;\n\
    \        if(at(id,m)<at(slots[u],m))std::swap(id,slots[u]);\n        if(r-l<=1)return;\n\
    \        if(at(id,l)<at(slots[u],l))insert(2*u,l,m,id);\n        else if(at(id,r-1)<at(slots[u],r-1))insert(2*u+1,m,r,id);\n\
    \    }\n    void segment(int u,int l,int r,int ql,int qr,int id){\n        if(ql<=l\
    \ && r<=qr){insert(u,l,r,id);return;}\n        const int m=l+(r-l)/2;\n      \
    \  if(ql<m)segment(2*u,l,m,ql,qr,id);\n        if(m<qr)segment(2*u+1,m,r,ql,qr,id);\n\
    \    }\n    void add(int len,int l,int r,I slope,int anchor,I exact){\n      \
    \  if(l>=r)return;\n        const int id=int(lines.size());\n        lines.push_back({slope,exact-slope*anchor});\n\
    \        segment(1,0,len,l,r,id);\n    }\n    void emit(int u,int l,int r,std::vector<I>&\
    \ out)const{\n        if(slots[u]){\n            const I d=lines[slots[u]].slope;\n\
    \            I v=at(slots[u],l);\n            for(int i=l;i<r;++i,v+=d)out[i]=std::min(out[i],v);\n\
    \        }\n        if(r-l>1){\n            const int m=l+(r-l)/2;\n         \
    \   emit(2*u,l,m,out);emit(2*u+1,m,r,out);\n        }\n    }\n};\n\nstruct Statistics\
    \ {int a=0,b=0,segments=0;};\n\ninline std::vector<I> product(Span a,Span b,int\
    \ cap=60000,int floor=1024,bool sample=true,Statistics* stat=nullptr){\n    if(a.empty()||b.empty()||std::min(a.size(),b.size())<std::size_t(floor))return\
    \ {};\n    const int len=int(a.size()+b.size()-1);\n    if(len>2'000'000 || (sample\
    \ && (!plausible(a)||!plausible(b))))return {};\n    const int budget=std::min(cap,std::max(64,len/3));\n\
    \    auto p=pieces(a,budget);\n    if(p.empty())return {};\n    auto q=pieces(b,budget/int(p.size()));\n\
    \    if(q.empty())return {};\n    Envelope env(len);\n    env.lines.reserve(1+2*p.size()*q.size());\n\
    \    for(const auto& x:p)for(const auto& y:q){\n        const int l=x.l+y.l,r=x.r+y.r+1;\n\
    \        const I v=I(a[x.l])+b[y.l];\n        const bool a_first=x.slope<=y.slope;\n\
    \        const I lo=a_first?x.slope:y.slope,hi=a_first?y.slope:x.slope;\n    \
    \    // Allocate index increments to the cheaper slope first.\n        const int\
    \ t=l+(a_first?x.r-x.l:y.r-y.l);\n        if(lo==hi)env.add(len,l,r,lo,l,v);\n\
    \        else{\n            env.add(len,l,t+1,lo,l,v);\n            env.add(len,t+1,r,hi,t,v+lo*(t-l));\n\
    \        }\n    }\n    std::vector<I> out(len,inf);\n    env.emit(1,0,len,out);\n\
    \    if(stat)*stat={int(p.size()),int(q.size()),int(env.lines.size())-1};\n  \
    \  return out;\n}\n} // namespace eez::fast::bounded_monotone_min_plus_detail::affine_pieces\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneAffinePieces.hpp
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
  timestamp: '2026-12-23 04:17:32+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneAffinePieces.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneAffinePieces.hpp
- /library/fast/convolution/detail/BoundedMonotoneAffinePieces.hpp.html
title: fast/convolution/detail/BoundedMonotoneAffinePieces.hpp
---
