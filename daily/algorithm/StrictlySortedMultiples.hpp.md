---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_09.cpp
    title: tests/sequence_transforms/range2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrictlySortedMultiples.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictlySortedMultiples.hpp
  bundledCode: "#line 2 \"daily/algorithm/StrictlySortedMultiples.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictlySortedMultiples.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictlySortedMultiples.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct SortedMultiplePlan\
    \ {\n  std::int64_t steps;\n  std::vector<std::int64_t> multiplier;\n};\ninline\
    \ SortedMultiplePlan strictly_sorted_multiples(const std::vector<int> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int x :\
    \ a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"nonpositive step\"\
    );\n    }\n  }\n  int n = static_cast<int>(a.size());\n  if (!n) {\n    return\
    \ {0, {}};\n  }\n  auto lim = std::numeric_limits<std::int64_t>::max();\n  SortedMultiplePlan\
    \ best{lim, {}};\n  bool found = false;\n  for (int p = 0; p < n; ++p) {\n   \
    \ std::vector<std::int64_t> m(n);\n    std::int64_t s = 0;\n    bool ok = true;\n\
    \    for (int direction : {-1, 1}) {\n      std::int64_t prev = 0;\n      for\
    \ (int j = p + direction; j >= 0 && j < n; j += direction) {\n        auto t =\
    \ prev / a[j] + 1;\n        if (t > lim - s || (found && s + t >= best.steps))\
    \ {\n          ok = false;\n          break;\n        }\n        s += t;\n   \
    \     m[j] = t * direction;\n        prev = t * a[j];\n      }\n      if (!ok)\
    \ {\n        break;\n      }\n    }\n    if (ok && (!found || s < best.steps))\
    \ {\n      found = true;\n      best = {s, std::move(m)};\n    }\n  }\n  if (!found)\
    \ {\n    throw std::overflow_error(\"minimum cost exceeds int64\");\n  }\n  return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictlySortedMultiples.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictlySortedMultiples.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct SortedMultiplePlan\
    \ {\n  std::int64_t steps;\n  std::vector<std::int64_t> multiplier;\n};\ninline\
    \ SortedMultiplePlan strictly_sorted_multiples(const std::vector<int> &a) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int x :\
    \ a) {\n    if (x <= 0) {\n      throw std::invalid_argument(\"nonpositive step\"\
    );\n    }\n  }\n  int n = static_cast<int>(a.size());\n  if (!n) {\n    return\
    \ {0, {}};\n  }\n  auto lim = std::numeric_limits<std::int64_t>::max();\n  SortedMultiplePlan\
    \ best{lim, {}};\n  bool found = false;\n  for (int p = 0; p < n; ++p) {\n   \
    \ std::vector<std::int64_t> m(n);\n    std::int64_t s = 0;\n    bool ok = true;\n\
    \    for (int direction : {-1, 1}) {\n      std::int64_t prev = 0;\n      for\
    \ (int j = p + direction; j >= 0 && j < n; j += direction) {\n        auto t =\
    \ prev / a[j] + 1;\n        if (t > lim - s || (found && s + t >= best.steps))\
    \ {\n          ok = false;\n          break;\n        }\n        s += t;\n   \
    \     m[j] = t * direction;\n        prev = t * a[j];\n      }\n      if (!ok)\
    \ {\n        break;\n      }\n    }\n    if (ok && (!found || s < best.steps))\
    \ {\n      found = true;\n      best = {s, std::move(m)};\n    }\n  }\n  if (!found)\
    \ {\n    throw std::overflow_error(\"minimum cost exceeds int64\");\n  }\n  return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrictlySortedMultiples.hpp
  requiredBy:
  - tests/sequence_transforms/range2_09.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrictlySortedMultiples.hpp
layout: document
title: "\u5404\u4F4D\u7F6E\u306E\u6307\u5B9A\u5E45\u306E\u6574\u6570\u500D\u3067\u72ED\
  \u7FA9\u5897\u52A0\u5217\u3092\u4F5C\u308B\u6700\u5C0F\u52A0\u6E1B\u7B97\u56DE\u6570"
---

位置 $i$ は 0 から始まり、一手でその値を $a_i$ だけ増減できる。狭義増加列を作る最小総手数と各位置の符号付き手数を求める。

## API

`eez::daily::strictly_sorted_multiples(steps)`

最小総手数と倍数係数列。係数が負なら減算。 各一歩幅は正の int。非正なら `invalid_argument`。最小手数が `int64_t` に収まらない場合は `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/StrictlySortedMultiples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=strictly_sorted_multiples({3,1,2}); assert(p.steps==2 && p.multiplier.size()==3);
}
~~~

## 成立する理由

最適解には 0 を含むものがある。含まないなら符号の境目の最も 0 に近い側の値を 0 にしても狭義順序を保ち手数が減る。0 の位置を固定すれば左右は独立で、外側へ一つ増やすごとに条件を満たす最小絶対値の倍数を選ぶのが最善。

**関連問題：** [CF1667A](https://codeforces.com/problemset/problem/1667/A)
