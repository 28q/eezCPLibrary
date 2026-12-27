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
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::sparse_curvature\
    \ {\nusing I=__int128_t;\nusing U64=std::uint64_t;\nusing Span=std::span<const\
    \ std::int64_t>;\n\nstruct Work { U64 rows=0,cols=0,cells=0; bool capped=false;\
    \ };\n\ninline I second(Span a,int i){return I(a[i-1])+a[i+1]-2*I(a[i]);}\n\n\
    inline I sampled_upper(Span a){\n    constexpr int samples=24;\n    const int\
    \ range=int(a.size())-2;\n    constexpr I none=-(I(1)<<100);\n    I high=none,next=none;\n\
    \    for(int i=0;i<samples;++i){\n        const I v=second(a,1+int(U64(2*i+1)*unsigned(range)/(2*samples)));\n\
    \        if(v>=high){next=high;high=v;}\n        else if(v>next)next=v;\n    }\n\
    \    return next;\n}\n\ntemplate<class Out,class Data>\nstd::vector<Out> relax(std::span<const\
    \ Data> a,std::span<const Data> b,\n                       const std::vector<int>&\
    \ rows,const std::vector<int>& cols){\n    const int n=int(a.size()),m=int(b.size());\n\
    \    std::vector<Out> z(n+(m-1));\n    for(int j=0;j<m;++j)z[j]=Out(a[0])+Out(b[j]);\n\
    \    for(int i=1;i<n;++i)z[m-1+i]=Out(a[i])+Out(b[m-1]);\n    for(int i=0;i<n;++i)z[i]=std::min(z[i],Out(a[i])+Out(b[0]));\n\
    \    for(int j=1;j<m;++j)z[n-1+j]=std::min(z[n-1+j],Out(a[n-1])+Out(b[j]));\n\
    \    for(int i:rows){\n        Out* const q=z.data()+i;\n        const Out x=a[i];\n\
    \        for(int j=0;j<m;++j)q[j]=std::min(q[j],Out(x+Out(b[j])));\n    }\n  \
    \  for(int j:cols){\n        Out* const q=z.data()+j;\n        const Out y=b[j];\n\
    \        for(int i=0;i<n;++i)q[i]=std::min(q[i],Out(Out(a[i])+y));\n    }\n  \
    \  return z;\n}\n\n// An interior leftmost minimum on a diagonal has strictly\
    \ positive\n// second difference: its predecessor is larger, its successor no\n\
    // smaller. If both marked tests fail, the sum of second differences\n// is nonpositive.\
    \ Endpoints and all marked rows/columns therefore\n// contain a true minimizer;\
    \ the choice of tau cannot affect validity.\ninline std::vector<I> with_threshold(Span\
    \ a,Span b,I tau,U64 cap,Work* work=nullptr){\n    if(a.empty()||b.empty())return\
    \ {};\n    const int n=int(a.size()),m=int(b.size());\n    std::vector<int> rows,cols;\n\
    \    U64 cells=0;\n    const auto refuse=[&](){\n        if(work)*work={rows.size(),cols.size(),cells,true};\n\
    \        return std::vector<I>{};\n    };\n    for(int i=1;i+1<n;++i)if(second(a,i)>tau){\n\
    \        if(U64(m)>cap-cells)return refuse();\n        cells+=m;rows.push_back(i);\n\
    \    }\n    for(int j=1;j+1<m;++j)if(-second(b,j)<tau){\n        if(U64(n)>cap-cells)return\
    \ refuse();\n        cells+=n;cols.push_back(j);\n    }\n    if(work)*work={rows.size(),cols.size(),cells,false};\n\
    \    if(cells==0)return relax<I>(a,b,rows,cols);\n    // The actual inputs are\
    \ nondecreasing; a full-width score is\n    // reduced to uint32 only after checking\
    \ the combined value range.\n    const I wa=I(a.back())-a[0],wb=I(b.back())-b[0],total=wa+wb;\n\
    \    if(total>std::numeric_limits<std::uint32_t>::max())return relax<I>(a,b,rows,cols);\n\
    \    using Z=std::uint32_t;\n    std::vector<Z> x(n),y(m);\n    for(int i=0;i<n;++i)x[i]=Z(I(a[i])-a[0]);\n\
    \    for(int j=0;j<m;++j)y[j]=Z(I(b[j])-b[0]);\n    const auto z=relax<Z,Z>(x,y,rows,cols);\n\
    \    const I base=I(a[0])+b[0];\n    std::vector<I> out(z.size());\n    for(std::size_t\
    \ k=0;k<z.size();++k)out[k]=base+z[k];\n    return out;\n}\n\ninline std::vector<I>\
    \ product(Span a,Span b,Work* work=nullptr,U64 max_work=24'000'000){\n    if(work)*work={};\n\
    \    if(a.size()<512||b.size()<512)return {};\n    const I x=sampled_upper(a),y=sampled_upper(b);\n\
    \    if(x+y>0)return {};\n    const I tau=x+(-y-x)/2;\n    return with_threshold(a,b,tau,std::min(max_work,32*U64(a.size()+b.size())),work);\n\
    }\n} // namespace eez::fast::bounded_monotone_min_plus_detail::sparse_curvature\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail::sparse_curvature\
    \ {\nusing I=__int128_t;\nusing U64=std::uint64_t;\nusing Span=std::span<const\
    \ std::int64_t>;\n\nstruct Work { U64 rows=0,cols=0,cells=0; bool capped=false;\
    \ };\n\ninline I second(Span a,int i){return I(a[i-1])+a[i+1]-2*I(a[i]);}\n\n\
    inline I sampled_upper(Span a){\n    constexpr int samples=24;\n    const int\
    \ range=int(a.size())-2;\n    constexpr I none=-(I(1)<<100);\n    I high=none,next=none;\n\
    \    for(int i=0;i<samples;++i){\n        const I v=second(a,1+int(U64(2*i+1)*unsigned(range)/(2*samples)));\n\
    \        if(v>=high){next=high;high=v;}\n        else if(v>next)next=v;\n    }\n\
    \    return next;\n}\n\ntemplate<class Out,class Data>\nstd::vector<Out> relax(std::span<const\
    \ Data> a,std::span<const Data> b,\n                       const std::vector<int>&\
    \ rows,const std::vector<int>& cols){\n    const int n=int(a.size()),m=int(b.size());\n\
    \    std::vector<Out> z(n+(m-1));\n    for(int j=0;j<m;++j)z[j]=Out(a[0])+Out(b[j]);\n\
    \    for(int i=1;i<n;++i)z[m-1+i]=Out(a[i])+Out(b[m-1]);\n    for(int i=0;i<n;++i)z[i]=std::min(z[i],Out(a[i])+Out(b[0]));\n\
    \    for(int j=1;j<m;++j)z[n-1+j]=std::min(z[n-1+j],Out(a[n-1])+Out(b[j]));\n\
    \    for(int i:rows){\n        Out* const q=z.data()+i;\n        const Out x=a[i];\n\
    \        for(int j=0;j<m;++j)q[j]=std::min(q[j],Out(x+Out(b[j])));\n    }\n  \
    \  for(int j:cols){\n        Out* const q=z.data()+j;\n        const Out y=b[j];\n\
    \        for(int i=0;i<n;++i)q[i]=std::min(q[i],Out(Out(a[i])+y));\n    }\n  \
    \  return z;\n}\n\n// An interior leftmost minimum on a diagonal has strictly\
    \ positive\n// second difference: its predecessor is larger, its successor no\n\
    // smaller. If both marked tests fail, the sum of second differences\n// is nonpositive.\
    \ Endpoints and all marked rows/columns therefore\n// contain a true minimizer;\
    \ the choice of tau cannot affect validity.\ninline std::vector<I> with_threshold(Span\
    \ a,Span b,I tau,U64 cap,Work* work=nullptr){\n    if(a.empty()||b.empty())return\
    \ {};\n    const int n=int(a.size()),m=int(b.size());\n    std::vector<int> rows,cols;\n\
    \    U64 cells=0;\n    const auto refuse=[&](){\n        if(work)*work={rows.size(),cols.size(),cells,true};\n\
    \        return std::vector<I>{};\n    };\n    for(int i=1;i+1<n;++i)if(second(a,i)>tau){\n\
    \        if(U64(m)>cap-cells)return refuse();\n        cells+=m;rows.push_back(i);\n\
    \    }\n    for(int j=1;j+1<m;++j)if(-second(b,j)<tau){\n        if(U64(n)>cap-cells)return\
    \ refuse();\n        cells+=n;cols.push_back(j);\n    }\n    if(work)*work={rows.size(),cols.size(),cells,false};\n\
    \    if(cells==0)return relax<I>(a,b,rows,cols);\n    // The actual inputs are\
    \ nondecreasing; a full-width score is\n    // reduced to uint32 only after checking\
    \ the combined value range.\n    const I wa=I(a.back())-a[0],wb=I(b.back())-b[0],total=wa+wb;\n\
    \    if(total>std::numeric_limits<std::uint32_t>::max())return relax<I>(a,b,rows,cols);\n\
    \    using Z=std::uint32_t;\n    std::vector<Z> x(n),y(m);\n    for(int i=0;i<n;++i)x[i]=Z(I(a[i])-a[0]);\n\
    \    for(int j=0;j<m;++j)y[j]=Z(I(b[j])-b[0]);\n    const auto z=relax<Z,Z>(x,y,rows,cols);\n\
    \    const I base=I(a[0])+b[0];\n    std::vector<I> out(z.size());\n    for(std::size_t\
    \ k=0;k<z.size();++k)out[k]=base+z[k];\n    return out;\n}\n\ninline std::vector<I>\
    \ product(Span a,Span b,Work* work=nullptr,U64 max_work=24'000'000){\n    if(work)*work={};\n\
    \    if(a.size()<512||b.size()<512)return {};\n    const I x=sampled_upper(a),y=sampled_upper(b);\n\
    \    if(x+y>0)return {};\n    const I tau=x+(-y-x)/2;\n    return with_threshold(a,b,tau,std::min(max_work,32*U64(a.size()+b.size())),work);\n\
    }\n} // namespace eez::fast::bounded_monotone_min_plus_detail::sparse_curvature\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp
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
  timestamp: '2026-12-23 04:47:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp
- /library/fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp.html
title: fast/convolution/detail/BoundedMonotoneSparseCurvature.hpp
---
