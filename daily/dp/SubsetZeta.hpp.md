---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/convolution/SubsetIntersectionHistogram.hpp
    title: "\u96C6\u5408\u5BFE\u306E\u5171\u901A\u90E8\u5206\u307E\u305F\u306F\u548C\
      \u96C6\u5408\u30B5\u30A4\u30BA\u306E\u5206\u5E03"
  - icon: ':warning:'
    path: tests/daily_dp_toolkit.cpp
    title: tests/daily_dp_toolkit.cpp
  - icon: ':warning:'
    path: tests/daily_quadratic_rank_and_symmetric.cpp
    title: tests/daily_quadratic_rank_and_symmetric.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/SubsetZeta.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SubsetZeta.hpp
  bundledCode: "#line 2 \"daily/dp/SubsetZeta.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/SubsetZeta.hpp.html\n\
    #include <bit>\n#include <cassert>\n#include <cstddef>\n#include <vector>\n\n\
    namespace eez::daily {\n// When superset is false, collect from subsets; otherwise\
    \ collect from supersets.\ntemplate<class T>\nvoid subset_zeta(std::vector<T>&\
    \ a, bool superset = false) {\n    assert(std::has_single_bit(a.size()));\n  \
    \  for (std::size_t bit = 1; bit < a.size(); bit <<= 1)\n        for (std::size_t\
    \ j = 0; j < a.size(); j += bit * 2)\n            for (std::size_t k = j; k <\
    \ j + bit; ++k)\n                if (superset) a[k] += a[k + bit];\n         \
    \       else a[k + bit] += a[k];\n}\n\ntemplate<class T>\nvoid subset_mobius(std::vector<T>&\
    \ a, bool superset = false) {\n    assert(std::has_single_bit(a.size()));\n  \
    \  for (std::size_t bit = 1; bit < a.size(); bit <<= 1)\n        for (std::size_t\
    \ j = 0; j < a.size(); j += bit * 2)\n            for (std::size_t k = j; k <\
    \ j + bit; ++k)\n                if (superset) a[k] -= a[k + bit];\n         \
    \       else a[k + bit] -= a[k];\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SubsetZeta.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/SubsetZeta.hpp.html\n#include <bit>\n\
    #include <cassert>\n#include <cstddef>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// When superset is false, collect from subsets; otherwise collect from supersets.\n\
    template<class T>\nvoid subset_zeta(std::vector<T>& a, bool superset = false)\
    \ {\n    assert(std::has_single_bit(a.size()));\n    for (std::size_t bit = 1;\
    \ bit < a.size(); bit <<= 1)\n        for (std::size_t j = 0; j < a.size(); j\
    \ += bit * 2)\n            for (std::size_t k = j; k < j + bit; ++k)\n       \
    \         if (superset) a[k] += a[k + bit];\n                else a[k + bit] +=\
    \ a[k];\n}\n\ntemplate<class T>\nvoid subset_mobius(std::vector<T>& a, bool superset\
    \ = false) {\n    assert(std::has_single_bit(a.size()));\n    for (std::size_t\
    \ bit = 1; bit < a.size(); bit <<= 1)\n        for (std::size_t j = 0; j < a.size();\
    \ j += bit * 2)\n            for (std::size_t k = j; k < j + bit; ++k)\n     \
    \           if (superset) a[k] -= a[k + bit];\n                else a[k + bit]\
    \ -= a[k];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/SubsetZeta.hpp
  requiredBy:
  - tests/daily_quadratic_rank_and_symmetric.cpp
  - tests/daily_dp_toolkit.cpp
  - daily/convolution/SubsetIntersectionHistogram.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/SubsetZeta.hpp
layout: document
title: "\u90E8\u5206\u96C6\u5408\u30FB\u4E0A\u4F4D\u96C6\u5408\u306E\u30BC\u30FC\u30BF\
  \u5909\u63DB"
---

部分集合を添字とする値の配列が与えられる。各集合について、その部分集合または上位集合の値を合計する。逆変換により元の配列を求められる。

## API

- `subset_zeta(a, superset=false)`：既定では $a[S]\gets\sum_{T\subseteq S}a[T]$ を in-place で計算。`true` では $T\supseteq S$ を集計する。
- `subset_mobius(a, superset=false)`：同じ方向のゼータ変換の逆変換。

## 制約（適用条件）

- 配列長 $N=2^k$。添字を $k$ ビットの集合と解釈する。
- ゼータ変換には可換な加算、逆変換には対応する減算が必要。
- $N\geq2$ で時間 $O(N\log N)$、追加空間 $O(1)$。$N=1$ では恒等変換。
