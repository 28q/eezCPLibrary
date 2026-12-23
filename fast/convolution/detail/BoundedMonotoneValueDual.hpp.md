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
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneValueDual.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneValueDual.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneValueDual.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneValueDual.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include <vector>\n\
    \nnamespace eez::fast::bounded_monotone_min_plus_detail::value_dual_detail {\n\
    using I = __int128_t;\nusing Span = std::span<const std::int64_t>;\n\n// The differences\
    \ of the reversed, complemented cumulative counts are the\n// value frequencies\
    \ in descending order; a gap contributes a run of zeros.\ninline int inverse_drops(Span\
    \ a) {\n    int prev=-1,drops=0;\n    const auto add=[&](int x) {\n        drops+=prev>=0\
    \ && prev<x;\n        prev=x;\n    };\n    for(int i=0,n=int(a.size());i<n;){\n\
    \        int j=i+1;\n        while(j<n && a[j]==a[i])++j;\n        if(i) {\n \
    \           if(I(a[i])-a[i-1]>1)add(0);\n            add(j-i);\n            if(drops>4)return\
    \ 5;\n        }\n        i=j;\n    }\n    return drops;\n}\n\ninline std::vector<std::int64_t>\
    \ inverse_curve(Span a,int scale) {\n    std::vector<std::int64_t> g(scale+1);\n\
    \    int j=int(a.size())-1;\n    for(int v=scale;v>=0;--v) {\n        const auto\
    \ t=std::int64_t(I(a.front())+v);\n        while(a[j]>t)--j;\n        g[scale-v]=int(a.size())-1-j;\n\
    \    }\n    return g;\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::value_dual_detail\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneValueDual.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneValueDual.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include <vector>\n\
    \nnamespace eez::fast::bounded_monotone_min_plus_detail::value_dual_detail {\n\
    using I = __int128_t;\nusing Span = std::span<const std::int64_t>;\n\n// The differences\
    \ of the reversed, complemented cumulative counts are the\n// value frequencies\
    \ in descending order; a gap contributes a run of zeros.\ninline int inverse_drops(Span\
    \ a) {\n    int prev=-1,drops=0;\n    const auto add=[&](int x) {\n        drops+=prev>=0\
    \ && prev<x;\n        prev=x;\n    };\n    for(int i=0,n=int(a.size());i<n;){\n\
    \        int j=i+1;\n        while(j<n && a[j]==a[i])++j;\n        if(i) {\n \
    \           if(I(a[i])-a[i-1]>1)add(0);\n            add(j-i);\n            if(drops>4)return\
    \ 5;\n        }\n        i=j;\n    }\n    return drops;\n}\n\ninline std::vector<std::int64_t>\
    \ inverse_curve(Span a,int scale) {\n    std::vector<std::int64_t> g(scale+1);\n\
    \    int j=int(a.size())-1;\n    for(int v=scale;v>=0;--v) {\n        const auto\
    \ t=std::int64_t(I(a.front())+v);\n        while(a[j]>t)--j;\n        g[scale-v]=int(a.size())-1-j;\n\
    \    }\n    return g;\n}\n\n} // namespace eez::fast::bounded_monotone_min_plus_detail::value_dual_detail\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneValueDual.hpp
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
  timestamp: '2026-12-23 03:25:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneValueDual.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneValueDual.hpp
- /library/fast/convolution/detail/BoundedMonotoneValueDual.hpp.html
title: fast/convolution/detail/BoundedMonotoneValueDual.hpp
---
