---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_08.cpp
    title: tests/sequence_transforms/range2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneSolidWeightedWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSolidWeightedWindow.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneSolidWeightedWindow.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSolidWeightedWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneSolidWeightedWindow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct SolidWeightPlan\
    \ {\n  std::int64_t score;\n  int left;\n  bool black;\n};\ninline SolidWeightPlan\
    \ one_solid_weighted_window(const std::vector<int> &a, int k) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (k <= 0 || static_cast<std::size_t>(k)\
    \ > a.size()) {\n    throw std::invalid_argument(\"invalid width\");\n  }\n  std::int64_t\
    \ free = 0, sum = 0, pos = 0;\n  for (int x : a) {\n    free += std::max(x, 0);\n\
    \  }\n  SolidWeightPlan best{std::numeric_limits<std::int64_t>::min(), 0, false};\n\
    \  for (int i = 0; i < static_cast<int>(a.size()); ++i) {\n    sum += a[i];\n\
    \    pos += std::max(a[i], 0);\n    if (i >= k) {\n      sum -= a[i - k];\n  \
    \    pos -= std::max(a[i - k], 0);\n    }\n    if (i + 1 >= k) {\n      auto v\
    \ = free - pos + std::max<std::int64_t>(0, sum);\n      if (v > best.score) {\n\
    \        best = {v, i + 1 - k, sum > 0};\n      }\n    }\n  }\n  return best;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSolidWeightedWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneSolidWeightedWindow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct SolidWeightPlan\
    \ {\n  std::int64_t score;\n  int left;\n  bool black;\n};\ninline SolidWeightPlan\
    \ one_solid_weighted_window(const std::vector<int> &a, int k) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (k <= 0 || static_cast<std::size_t>(k)\
    \ > a.size()) {\n    throw std::invalid_argument(\"invalid width\");\n  }\n  std::int64_t\
    \ free = 0, sum = 0, pos = 0;\n  for (int x : a) {\n    free += std::max(x, 0);\n\
    \  }\n  SolidWeightPlan best{std::numeric_limits<std::int64_t>::min(), 0, false};\n\
    \  for (int i = 0; i < static_cast<int>(a.size()); ++i) {\n    sum += a[i];\n\
    \    pos += std::max(a[i], 0);\n    if (i >= k) {\n      sum -= a[i - k];\n  \
    \    pos -= std::max(a[i - k], 0);\n    }\n    if (i + 1 >= k) {\n      auto v\
    \ = free - pos + std::max<std::int64_t>(0, sum);\n      if (v > best.score) {\n\
    \        best = {v, i + 1 - k, sum > 0};\n      }\n    }\n  }\n  return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneSolidWeightedWindow.hpp
  requiredBy:
  - tests/sequence_transforms/range2_08.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneSolidWeightedWindow.hpp
layout: document
title: "\u4E00\u3064\u306E\u56FA\u5B9A\u9577\u533A\u9593\u3092\u5358\u8272\u3068\u3059\
  \u308B\u4E8C\u8272\u5857\u308A\u306E\u6700\u5927\u5F97\u70B9"
---

各点を白か黒にし、選んだ長さ $K$ の一つの区間だけは全体を同色にする。黒い点の重み和を最大化する。

## API

`eez::daily::one_solid_weighted_window(a, k)`

最大得点、採用した半開区間の左端、区間を黒くするかどうか。 $1\le K\le N$ でなければ `invalid_argument`。区間外は正の重みの点のみ黒にすればよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/OneSolidWeightedWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=one_solid_weighted_window({4,-5,2,3},2); assert(p.score==9);
}
~~~

## 成立する理由

区間外は全て自由なので正の重みだけ回収できる。区間内は全黒の総和か全白の 0 の二択。このため窓の総和と正の重みの和を一つずつスライドして全候補を比較できる。

**関連問題：** [AGC008B](https://atcoder.jp/contests/agc008/tasks/agc008_b)
