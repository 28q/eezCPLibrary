---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_49.cpp
    title: tests/sequence_transforms/range2_49.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementMultipleCoverage.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementMultipleCoverage.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IncrementMultipleCoverage.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementMultipleCoverage.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementMultipleCoverage.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\n\
    increment_multiple_coverage(const std::vector<std::uint64_t> &a,\n           \
    \                 const std::vector<std::uint64_t> &targets) {\n  using U = std::uint64_t;\n\
    \  constexpr U bound = 1000000000000000000ULL;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2) || targets.size() > 8) {\n    throw std::length_error(\"at most 8 targets\"\
    );\n  }\n  std::vector<U> t;\n  for (U x : targets) {\n    if (!x) {\n      throw\
    \ std::invalid_argument(\"zero divisor\");\n    }\n    if (std::find(t.begin(),\
    \ t.end(), x) == t.end()) {\n      t.push_back(x);\n    }\n  }\n  int s = 1 <<\
    \ t.size();\n  std::vector<U> lcm(s, 1);\n  for (int mask = 1; mask < s; ++mask)\
    \ {\n    int b = int(std::countr_zero(unsigned(mask)));\n    U v = lcm[mask &\
    \ (mask - 1)], z = t[b] / std::gcd(v, t[b]);\n    if (z > bound / v) {\n     \
    \ throw std::length_error(\"combined lcm exceeds 1e18\");\n    }\n    lcm[mask]\
    \ = v * z;\n  }\n  if (s == 1) {\n    return 0;\n  }\n  if (a.empty()) {\n   \
    \ return std::nullopt;\n  }\n  std::vector<U> dp(s, bound + 1);\n  dp[0] = 0;\n\
    \  for (U x : a) {\n    auto next = dp;\n    std::vector<U> cost(s);\n    for\
    \ (int m = 1; m < s; ++m) {\n      cost[m] = (lcm[m] - (x % lcm[m])) % lcm[m];\n\
    \    }\n    for (int m = 0; m < s; ++m) {\n      int left = (s - 1) ^ m;\n   \
    \   if (dp[m] > bound) {\n        continue;\n      }\n      for (int u = left;\
    \ u; u = (u - 1) & left) {\n        next[m | u] = std::min(next[m | u], dp[m]\
    \ + cost[u]);\n      }\n    }\n    dp.swap(next);\n  }\n  return dp.back();\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncrementMultipleCoverage.hpp
  requiredBy:
  - tests/sequence_transforms/range2_49.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncrementMultipleCoverage.hpp
layout: document
title: "\u6307\u5B9A\u3057\u305F\u5404\u6570\u306E\u500D\u6570\u304C\u4E00\u3064\u4EE5\
  \u4E0A\u73FE\u308C\u308B\u3088\u3046\u5358\u4F4D\u52A0\u7B97\u3059\u308B"
---

非負整数列を一点ずつ 1 増やす。少数の指定値のそれぞれについて、少なくとも一要素がその倍数となるまでの最少操作数を求める。

## API

`eez::daily::increment_multiple_coverage(a,targets)`

同じ要素が複数の指定値を兼ねてもよい。列が空で未達の指定値があれば nullopt。 指定値は正、入力上限 8 個、全体の最小公倍数は $10^{18}$ 以下。指定なしは 0 手。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N3^T+T2^T)$ 時間、$O(2^T)$ 空間（$T$ は異なる指定値数、64 ビット演算）。

## 使用例

~~~cpp
#include "daily/algorithm/IncrementMultipleCoverage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=increment_multiple_coverage({5,7},{3,4}); assert(q && *q==2);
}
~~~

## 成立する理由

一要素で担当する集合を固定すると、次の最小公倍数の倍数まで進むのが最適。既に充足した集合を状態にし、残る集合の各部分集合をこの要素に割り当てる。

**関連問題：** [ARC166B](https://atcoder.jp/contests/arc166/tasks/arc166_b)
