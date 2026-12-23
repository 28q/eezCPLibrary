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
    path: fast/convolution/detail/BoundedMonotonePackedSearch.hpp
    title: fast/convolution/detail/BoundedMonotonePackedSearch.hpp
  - icon: ':warning:'
    path: fast/convolution/detail/BoundedMonotoneParity.hpp
    title: fast/convolution/detail/BoundedMonotoneParity.hpp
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
    - https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneWork.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneWork.hpp
  bundledCode: "#line 2 \"fast/convolution/detail/BoundedMonotoneWork.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneWork.hpp.html\n\
    #include <cstdint>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail {\n\
    // Per-call watchdog for heuristic tree searches. Charge expanded dyadic\n// nodes\
    \ once per completed diagonal (or a fixed-size SIMD packet). Every\n// internal\
    \ node has two children, every leaf tests a fixed number of pairs,\n// and root/edge\
    \ work is O(log L) per output. The last group's overshoot is\n// O(min(n,m)).\
    \ No partial output is usable; the public caller starts a fresh\n// exact computation\
    \ if this particular signal is raised.\nstruct TreeBudgetExceeded {};\nstruct\
    \ TreeBudget {\n    std::uint64_t remaining;\n    void charge(std::uint64_t expanded)\
    \ {\n        if (expanded > remaining) throw TreeBudgetExceeded{};\n        remaining\
    \ -= expanded;\n    }\n};\n} // namespace eez::fast::bounded_monotone_min_plus_detail\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/detail/BoundedMonotoneWork.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/convolution/detail/BoundedMonotoneWork.hpp.html\n\
    #include <cstdint>\n\nnamespace eez::fast::bounded_monotone_min_plus_detail {\n\
    // Per-call watchdog for heuristic tree searches. Charge expanded dyadic\n// nodes\
    \ once per completed diagonal (or a fixed-size SIMD packet). Every\n// internal\
    \ node has two children, every leaf tests a fixed number of pairs,\n// and root/edge\
    \ work is O(log L) per output. The last group's overshoot is\n// O(min(n,m)).\
    \ No partial output is usable; the public caller starts a fresh\n// exact computation\
    \ if this particular signal is raised.\nstruct TreeBudgetExceeded {};\nstruct\
    \ TreeBudget {\n    std::uint64_t remaining;\n    void charge(std::uint64_t expanded)\
    \ {\n        if (expanded > remaining) throw TreeBudgetExceeded{};\n        remaining\
    \ -= expanded;\n    }\n};\n} // namespace eez::fast::bounded_monotone_min_plus_detail\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/convolution/detail/BoundedMonotoneWork.hpp
  requiredBy:
  - fast/convolution/detail/BoundedMonotonePackedSearch.hpp
  - fast/convolution/detail/BoundedMonotoneParity.hpp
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
  timestamp: '2026-12-23 21:24:55+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/convolution/detail/BoundedMonotoneWork.hpp
layout: document
redirect_from:
- /library/fast/convolution/detail/BoundedMonotoneWork.hpp
- /library/fast/convolution/detail/BoundedMonotoneWork.hpp.html
title: fast/convolution/detail/BoundedMonotoneWork.hpp
---
