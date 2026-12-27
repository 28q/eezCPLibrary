---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/NeighborUnitTransfer.hpp
    title: "\u96A3\u306B 1 \u500B\u305A\u3064\u79FB\u3057\u3066\u76EE\u6A19\u5217\u306B\
      \u5408\u308F\u305B\u308B\uFF08\u76F4\u7DDA\u30FB\u5186\u74B0\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KBestSpanningTrees.hpp
    title: "\u91CD\u307F\u9806\u306E\u4E0A\u4F4D K \u5168\u57DF\u6728 (KBestSpanningTrees)"
  - icon: ':warning:'
    path: daily/tree/SignedMaximumTreePath.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u68EE\u306E\u6700\u5927\u91CD\u307F\u30D1\u30B9\
      \ (SignedMaximumTreePath)"
  - icon: ':warning:'
    path: tests/daily_graph_constrained_spanning.cpp
    title: tests/daily_graph_constrained_spanning.cpp
  - icon: ':warning:'
    path: tests/daily_neighbor_unit_transfer.cpp
    title: tests/daily_neighbor_unit_transfer.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/k_best_spanning_trees_mst_projection.test.cpp
    title: verify/verify-yosupo-graph/k_best_spanning_trees_mst_projection.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/detail/WideGraphSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/detail/WideGraphSum.hpp
  bundledCode: "#line 2 \"daily/graph/detail/WideGraphSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/detail/WideGraphSum.hpp.html\n\
    #include <bit>\n#include <compare>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily::wide_graph_detail {\n// Enough for sums\
    \ of at most int-sized many int64 integers.\nstruct WideSum {\n    std::int64_t\
    \ hi;\n    std::uint64_t lo;\n    explicit WideSum(std::int64_t value=0):hi(value<0\
    \ ? -1 : 0),lo(static_cast<std::uint64_t>(value)) {}\n    friend WideSum operator+(WideSum\
    \ a,WideSum b) {\n        const auto sum=a.lo+b.lo;\n        a.hi+=b.hi+static_cast<std::int64_t>(sum<a.lo);\n\
    \        a.lo=sum;\n        return a;\n    }\n    friend auto operator<=>(WideSum,WideSum)=default;\n\
    \    std::int64_t narrow() const {\n        constexpr auto sign=std::uint64_t{1}<<63;\n\
    \        if ((hi==0 && lo<sign) || (hi==-1 && lo>=sign)) return std::bit_cast<std::int64_t>(lo);\n\
    \        throw std::overflow_error(\"graph sum outside signed64\");\n    }\n};\n\
    }  // namespace eez::daily::wide_graph_detail\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/detail/WideGraphSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/detail/WideGraphSum.hpp.html\n\
    #include <bit>\n#include <compare>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily::wide_graph_detail {\n// Enough for sums\
    \ of at most int-sized many int64 integers.\nstruct WideSum {\n    std::int64_t\
    \ hi;\n    std::uint64_t lo;\n    explicit WideSum(std::int64_t value=0):hi(value<0\
    \ ? -1 : 0),lo(static_cast<std::uint64_t>(value)) {}\n    friend WideSum operator+(WideSum\
    \ a,WideSum b) {\n        const auto sum=a.lo+b.lo;\n        a.hi+=b.hi+static_cast<std::int64_t>(sum<a.lo);\n\
    \        a.lo=sum;\n        return a;\n    }\n    friend auto operator<=>(WideSum,WideSum)=default;\n\
    \    std::int64_t narrow() const {\n        constexpr auto sign=std::uint64_t{1}<<63;\n\
    \        if ((hi==0 && lo<sign) || (hi==-1 && lo>=sign)) return std::bit_cast<std::int64_t>(lo);\n\
    \        throw std::overflow_error(\"graph sum outside signed64\");\n    }\n};\n\
    }  // namespace eez::daily::wide_graph_detail\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/detail/WideGraphSum.hpp
  requiredBy:
  - tests/daily_graph_constrained_spanning.cpp
  - tests/daily_neighbor_unit_transfer.cpp
  - daily/tree/SignedMaximumTreePath.hpp
  - daily/graph/KBestSpanningTrees.hpp
  - daily/algorithm/NeighborUnitTransfer.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/k_best_spanning_trees_mst_projection.test.cpp
documentation_of: daily/graph/detail/WideGraphSum.hpp
layout: document
title: "\u30B0\u30E9\u30D5\u91CD\u307F\u306E\u62E1\u5F35\u548C\u306E\u5185\u90E8\u88DC\
  \u52A9"
---

## 内部 API

`eez::daily::wide_graph_detail::WideSum` は、符号付き64ビットの重みを `int` の範囲に収まる個数だけ加算するための内部型。単体の公開 API や任意精度整数ではない。

64ビット整数からの構築、`operator+`、比較を使える。`narrow()` は値を符号付き64ビットへ戻し、範囲外なら `std::overflow_error`。

## 計算量

構築・加算・比較・`narrow()` はいずれも $$O(1)$$ 時間・領域。
