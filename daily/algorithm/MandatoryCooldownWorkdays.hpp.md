---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_07.cpp
    title: tests/sequence_transforms/range2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryCooldownWorkdays.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryCooldownWorkdays.hpp
  bundledCode: "#line 2 \"daily/algorithm/MandatoryCooldownWorkdays.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryCooldownWorkdays.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryCooldownWorkdays.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> mandatory_cooldown_workdays(const\
    \ std::vector<bool> &a,\n                                                    \
    \               int k, int cooldown) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0 || cooldown < 0) {\n    throw std::invalid_argument(\"negative schedule parameter\"\
    );\n  }\n  int n = static_cast<int>(a.size());\n  if (k > n) {\n    return std::nullopt;\n\
    \  }\n  std::vector<int> early, late, out;\n  for (std::int64_t i = 0; i < n &&\
    \ static_cast<int>(early.size()) < k; ++i) {\n    if (a[i]) {\n      early.push_back(static_cast<int>(i));\n\
    \      i += cooldown;\n    }\n  }\n  if (static_cast<int>(early.size()) < k) {\n\
    \    return std::nullopt;\n  }\n  for (std::int64_t i = n - 1; i >= 0 && static_cast<int>(late.size())\
    \ < k; --i) {\n    if (a[i]) {\n      late.push_back(static_cast<int>(i));\n \
    \     i -= cooldown;\n    }\n  }\n  for (int i = 0; i < k; ++i) {\n    if (early[i]\
    \ == late[k - 1 - i]) {\n      out.push_back(early[i]);\n    }\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryCooldownWorkdays.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryCooldownWorkdays.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> mandatory_cooldown_workdays(const\
    \ std::vector<bool> &a,\n                                                    \
    \               int k, int cooldown) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0 || cooldown < 0) {\n    throw std::invalid_argument(\"negative schedule parameter\"\
    );\n  }\n  int n = static_cast<int>(a.size());\n  if (k > n) {\n    return std::nullopt;\n\
    \  }\n  std::vector<int> early, late, out;\n  for (std::int64_t i = 0; i < n &&\
    \ static_cast<int>(early.size()) < k; ++i) {\n    if (a[i]) {\n      early.push_back(static_cast<int>(i));\n\
    \      i += cooldown;\n    }\n  }\n  if (static_cast<int>(early.size()) < k) {\n\
    \    return std::nullopt;\n  }\n  for (std::int64_t i = n - 1; i >= 0 && static_cast<int>(late.size())\
    \ < k; --i) {\n    if (a[i]) {\n      late.push_back(static_cast<int>(i));\n \
    \     i -= cooldown;\n    }\n  }\n  for (int i = 0; i < k; ++i) {\n    if (early[i]\
    \ == late[k - 1 - i]) {\n      out.push_back(early[i]);\n    }\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MandatoryCooldownWorkdays.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MandatoryCooldownWorkdays.hpp
layout: document
title: "\u4F11\u307F\u65E5\u6570\u3092\u5B88\u308B\u5168\u52E4\u52D9\u4E88\u5B9A\u306B\
  \u5171\u901A\u3059\u308B\u52E4\u52D9\u65E5"
---

勤務可否が日別に与えられる。勤務後は少なくとも $C$ 日休み、合計ちょうど $K$ 日働く。どの有効な予定でも必ず働く日を全て求める。

## API

`eez::daily::mandatory_cooldown_workdays(available, k, cooldown)`

必須日の昇順リスト、または予定なし。 可用日は `vector<bool>`、日付は 0 始まり。回数・休養日数が負なら `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、出力を含む領域 $O(\min(N,K))$。

## 使用例

~~~cpp
#include "daily/algorithm/MandatoryCooldownWorkdays.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=mandatory_cooldown_workdays({true,false,true,false,true},3,1); assert(p && p->size()==3);
}
~~~

## 成立する理由

左から最速と右から最遅の二通りで勤務日を詰めると第 $j$ 勤務日の上下界になる。両者が一致する日は必須。それ以外のある日 $t$ は、$t$ より前の最速勤務の接頭部と $t$ より後の最遅勤務の接尾部を同じ順位でつなげて避けられる。最遅側の境目は最速側より早くないので休養間隔を壊さない。

**関連問題：** [ABC161E](https://atcoder.jp/contests/abc161/tasks/abc161_e)
