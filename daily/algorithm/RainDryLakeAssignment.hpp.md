---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_12.cpp
    title: tests/sequence_transforms/range2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_64.cpp
    title: tests/sequence_transforms/range2_64.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RainDryLakeAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RainDryLakeAssignment.hpp
  bundledCode: "#line 2 \"daily/algorithm/RainDryLakeAssignment.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RainDryLakeAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RainDryLakeAssignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<int>> rain_dry_lake_assignment(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative lake\"\
    );\n    }\n  }\n  std::set<int> dry;\n  std::map<int, int> last;\n  std::vector<int>\
    \ out(a.size(), -1);\n  for (int i = 0; i < (int)a.size(); ++i) {\n    if (!a[i])\
    \ {\n      out[i] = 0;\n      dry.insert(i);\n      continue;\n    }\n    auto\
    \ [p, new_lake] = last.emplace(a[i], i);\n    if (!new_lake) {\n      auto use\
    \ = dry.upper_bound(p->second);\n      if (use == dry.end()) {\n        return\
    \ std::nullopt;\n      }\n      out[*use] = a[i];\n      dry.erase(use);\n   \
    \   p->second = i;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RainDryLakeAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RainDryLakeAssignment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::vector<int>> rain_dry_lake_assignment(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative lake\"\
    );\n    }\n  }\n  std::set<int> dry;\n  std::map<int, int> last;\n  std::vector<int>\
    \ out(a.size(), -1);\n  for (int i = 0; i < (int)a.size(); ++i) {\n    if (!a[i])\
    \ {\n      out[i] = 0;\n      dry.insert(i);\n      continue;\n    }\n    auto\
    \ [p, new_lake] = last.emplace(a[i], i);\n    if (!new_lake) {\n      auto use\
    \ = dry.upper_bound(p->second);\n      if (use == dry.end()) {\n        return\
    \ std::nullopt;\n      }\n      out[*use] = a[i];\n      dry.erase(use);\n   \
    \   p->second = i;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RainDryLakeAssignment.hpp
  requiredBy:
  - tests/sequence_transforms/range2_12.cpp
  - tests/sequence_transforms/range2_64.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RainDryLakeAssignment.hpp
layout: document
title: "\u540C\u5024\u306E\u9023\u7D9A\u51FA\u73FE\u9593\u3078\u306E\u7A7A\u304D\u4F4D\
  \u7F6E\u306E\u91CD\u8907\u306A\u3057\u5272\u5F53"
---

非負整数列 $A$ に対し、各正整数値の連続する二出現位置の間に、$A_i=0$ の未使用位置を一つずつ割り当てられるか判定し、割当を復元する。同じ零位置は二つの要求に使えない。

関連する一般版: [初期・最終状態指定付きの割当](LakeDrainCompletion.hpp.html)。 一般版で初期状態を全て 0、最終状態を各正整数値の出現の有無にすれば同じ可否になる。各値の最後の出現後の割当を省いてよいため。

## API

`eez::daily::rain_dry_lake_assignment(weather)`

実現する添字ごとの割当。正整数の出現位置は `-1`、未使用の零位置は `0`、使用する零位置は割当先の正整数値。不能なら `nullopt`。 列中の負数は `invalid_argument`。同じ正整数値が複数回出現してよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RainDryLakeAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=rain_dry_lake_assignment({1,2,0,0,2,1}); assert(p && (*p)[2]==2 && (*p)[3]==1);
}
~~~

## 成立する理由

同値の連続出現対を区間とみなす。右端の昇順に処理し、区間内の未使用零位置のうち最小の位置を割り当てる。より後の位置を使う解との差し替えで、以後の要求に残る候補は不利にならない。

**関連問題：** [LC1488](https://leetcode.com/problems/avoid-flood-in-the-city/)
