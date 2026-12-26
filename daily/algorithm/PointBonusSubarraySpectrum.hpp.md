---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_20.cpp
    title: tests/sequence_transforms/range2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PointBonusSubarraySpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PointBonusSubarraySpectrum.hpp
  bundledCode: "#line 2 \"daily/algorithm/PointBonusSubarraySpectrum.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PointBonusSubarraySpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PointBonusSubarraySpectrum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t>\
    \ point_bonus_subarray_spectrum(const std::vector<int> &a, int x) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  const int n = (int)a.size();\n  std::vector<I> best(n + 1, std::numeric_limits<I>::min());\n\
    \  best[0] = 0;\n  for (int l = 0; l < n; ++l) {\n    I sum = 0;\n    for (int\
    \ r = l; r < n; ++r) {\n      sum += a[r];\n      int len = r - l + 1;\n     \
    \ best[len] = std::max(best[len], sum);\n    }\n  }\n  std::vector<I> out(n +\
    \ 1);\n  for (int k = 0; k <= n; ++k) {\n    for (int len = 1; len <= n; ++len)\
    \ {\n      int inside = x >= 0 ? std::min(k, len) : std::max(0, k - (n - len));\n\
    \      out[k] = std::max(out[k], best[len] + static_cast<I>(inside) * x);\n  \
    \  }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PointBonusSubarraySpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PointBonusSubarraySpectrum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t>\
    \ point_bonus_subarray_spectrum(const std::vector<int> &a, int x) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  using I = std::int64_t;\n\
    \  const int n = (int)a.size();\n  std::vector<I> best(n + 1, std::numeric_limits<I>::min());\n\
    \  best[0] = 0;\n  for (int l = 0; l < n; ++l) {\n    I sum = 0;\n    for (int\
    \ r = l; r < n; ++r) {\n      sum += a[r];\n      int len = r - l + 1;\n     \
    \ best[len] = std::max(best[len], sum);\n    }\n  }\n  std::vector<I> out(n +\
    \ 1);\n  for (int k = 0; k <= n; ++k) {\n    for (int len = 1; len <= n; ++len)\
    \ {\n      int inside = x >= 0 ? std::min(k, len) : std::max(0, k - (n - len));\n\
    \      out[k] = std::max(out[k], best[len] + static_cast<I>(inside) * x);\n  \
    \  }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PointBonusSubarraySpectrum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_20.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PointBonusSubarraySpectrum.hpp
layout: document
title: "\u6307\u5B9A\u500B\u6570\u306E\u70B9\u306B\u52A0\u7B97\u3057\u305F\u5F8C\u306E\
  \u6700\u5927\u533A\u9593\u548C\u3092\u500B\u6570\u5225\u306B\u6C42\u3081\u308B"
---

整数列のちょうど $k$ 個の相異なる位置に一定値 $X$ を加算し、その後で一つの連続区間を残す。得られる最大和を全ての $k$ について求める。

## API

`eez::daily::point_bonus_subarray_spectrum(a,x)`

$k=0,\ldots,N$ の順の最大区間和。空区間を残せば零。 $X$ は正・零・負を許す。元の値と $X$ は int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PointBonusSubarraySpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=point_bonus_subarray_spectrum({1,-2,3},2); assert(p.back()==8 && p.front()==3);
}
~~~

## 成立する理由

長さ $L$ ごとに元の区間和の最大値を計算する。ボーナスをできるだけ内側、罰点をできるだけ外側に置けばよいので、採用区間内の加算点数は $X\ge0$ で $\min(k,L)$、負なら $\max(0,k+L-N)$ が最適。

**関連問題：** [CF1644C](https://codeforces.com/contest/1644/problem/C)
