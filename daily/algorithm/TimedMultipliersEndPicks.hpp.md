---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_06.cpp
    title: tests/sequence_transforms/range2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TimedMultipliersEndPicks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedMultipliersEndPicks.hpp
  bundledCode: "#line 2 \"daily/algorithm/TimedMultipliersEndPicks.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedMultipliersEndPicks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TimedMultipliersEndPicks.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ timed_multipliers_end_picks(const std::vector<int> &a,\n                   \
    \                             const std::vector<int> &weights) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (weights.size() > a.size())\
    \ {\n    throw std::invalid_argument(\"too many moves\");\n  }\n  int m = static_cast<int>(weights.size()),\
    \ n = static_cast<int>(a.size());\n  std::vector<std::int64_t> d(m + 1);\n  auto\
    \ add = [](std::int64_t x, std::int64_t y) {\n    if ((y > 0 && x > std::numeric_limits<std::int64_t>::max()\
    \ - y) ||\n        (y < 0 && x < std::numeric_limits<std::int64_t>::min() - y))\
    \ {\n      throw std::overflow_error(\"score out of range\");\n    }\n    return\
    \ x + y;\n  };\n  for (int i = m - 1; i >= 0; --i) {\n    for (int l = 0; l <=\
    \ i; ++l) {\n      int r = n - 1 - i + l;\n      auto x = add(d[l + 1], std::int64_t(a[l])\
    \ * weights[i]),\n           y = add(d[l], std::int64_t(a[r]) * weights[i]);\n\
    \      d[l] = std::max(x, y);\n    }\n  }\n  return d[0];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedMultipliersEndPicks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TimedMultipliersEndPicks.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ timed_multipliers_end_picks(const std::vector<int> &a,\n                   \
    \                             const std::vector<int> &weights) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (weights.size() > a.size())\
    \ {\n    throw std::invalid_argument(\"too many moves\");\n  }\n  int m = static_cast<int>(weights.size()),\
    \ n = static_cast<int>(a.size());\n  std::vector<std::int64_t> d(m + 1);\n  auto\
    \ add = [](std::int64_t x, std::int64_t y) {\n    if ((y > 0 && x > std::numeric_limits<std::int64_t>::max()\
    \ - y) ||\n        (y < 0 && x < std::numeric_limits<std::int64_t>::min() - y))\
    \ {\n      throw std::overflow_error(\"score out of range\");\n    }\n    return\
    \ x + y;\n  };\n  for (int i = m - 1; i >= 0; --i) {\n    for (int l = 0; l <=\
    \ i; ++l) {\n      int r = n - 1 - i + l;\n      auto x = add(d[l + 1], std::int64_t(a[l])\
    \ * weights[i]),\n           y = add(d[l], std::int64_t(a[r]) * weights[i]);\n\
    \      d[l] = std::max(x, y);\n    }\n  }\n  return d[0];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TimedMultipliersEndPicks.hpp
  requiredBy:
  - tests/sequence_transforms/range2_06.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TimedMultipliersEndPicks.hpp
layout: document
title: "\u4E21\u7AEF\u524A\u9664\u9806\u306B\u3088\u308B\u6307\u5B9A\u91CD\u307F\u4ED8\
  \u304D\u53D6\u5F97\u5024\u306E\u7DCF\u548C\u6700\u5927\u5316"
---

整数列の左右いずれかの端を一つずつ取り除く。第 $i$ 手に取る値と指定倍率 $W_i$ の積を得点とし、全倍率を使う最大得点を求める。

## API

`eez::daily::timed_multipliers_end_picks(a, weights)`

最大得点。端のどちらを選ぶかは各時刻に変えられる。 倍率数が列長を超える場合は `invalid_argument`。各手の得点と全候補の途中得点が `int64_t` に収まらない場合は `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $M$ 個の倍率に対して時間 $O(M^2)$、領域 $O(M)$。

## 使用例

~~~cpp
#include "daily/algorithm/TimedMultipliersEndPicks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(timed_multipliers_end_picks({1,2,3},{3,2,1})==14);
}
~~~

## 成立する理由

処理時刻と、ここまでに左端から取った個数を決めると、右端から取った個数も残る左右端も決まる。最後からこの二選択を比較すればよく、一層の配列を左から上書きできる。

**関連問題：** [LC1770](https://leetcode.com/problems/maximum-score-from-performing-multiplication-operations/)
