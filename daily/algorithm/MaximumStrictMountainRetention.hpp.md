---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_05.cpp
    title: tests/sequence_transforms/range2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumStrictMountainRetention.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumStrictMountainRetention.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumStrictMountainRetention.hpp\"\n \
    \            // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumStrictMountainRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumStrictMountainRetention.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>>\nmaximum_strict_mountain_retention(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  std::vector<int> len(n), dec(n), prev(n, -1),\
    \ next(n, -1);\n  auto pass = [&](bool reverse, std::vector<int> &size, std::vector<int>\
    \ &parent) {\n    std::vector<int> vals, where;\n    for (int t = 0; t < n; ++t)\
    \ {\n      int i = reverse ? n - 1 - t : t;\n      auto p = static_cast<int>(std::lower_bound(vals.begin(),\
    \ vals.end(), a[i]) - vals.begin());\n      size[i] = p + 1;\n      if (p) {\n\
    \        parent[i] = where[p - 1];\n      }\n      if (p == static_cast<int>(vals.size()))\
    \ {\n        vals.push_back(a[i]);\n        where.push_back(i);\n      } else\
    \ {\n        vals[p] = a[i];\n        where[p] = i;\n      }\n    }\n  };\n  pass(false,\
    \ len, prev);\n  pass(true, dec, next);\n  int peak = -1;\n  for (int i = 0; i\
    \ < n; ++i) {\n    if (len[i] > 1 && dec[i] > 1 && (peak == -1 || len[i] + dec[i]\
    \ > len[peak] + dec[peak])) {\n      peak = i;\n    }\n  }\n  if (peak < 0) {\n\
    \    return std::nullopt;\n  }\n  std::vector<int> out;\n  for (int i = peak;\
    \ i >= 0; i = prev[i]) {\n    out.push_back(i);\n  }\n  std::reverse(out.begin(),\
    \ out.end());\n  for (int i = next[peak]; i >= 0; i = next[i]) {\n    out.push_back(i);\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumStrictMountainRetention.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumStrictMountainRetention.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>>\nmaximum_strict_mountain_retention(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  std::vector<int> len(n), dec(n), prev(n, -1),\
    \ next(n, -1);\n  auto pass = [&](bool reverse, std::vector<int> &size, std::vector<int>\
    \ &parent) {\n    std::vector<int> vals, where;\n    for (int t = 0; t < n; ++t)\
    \ {\n      int i = reverse ? n - 1 - t : t;\n      auto p = static_cast<int>(std::lower_bound(vals.begin(),\
    \ vals.end(), a[i]) - vals.begin());\n      size[i] = p + 1;\n      if (p) {\n\
    \        parent[i] = where[p - 1];\n      }\n      if (p == static_cast<int>(vals.size()))\
    \ {\n        vals.push_back(a[i]);\n        where.push_back(i);\n      } else\
    \ {\n        vals[p] = a[i];\n        where[p] = i;\n      }\n    }\n  };\n  pass(false,\
    \ len, prev);\n  pass(true, dec, next);\n  int peak = -1;\n  for (int i = 0; i\
    \ < n; ++i) {\n    if (len[i] > 1 && dec[i] > 1 && (peak == -1 || len[i] + dec[i]\
    \ > len[peak] + dec[peak])) {\n      peak = i;\n    }\n  }\n  if (peak < 0) {\n\
    \    return std::nullopt;\n  }\n  std::vector<int> out;\n  for (int i = peak;\
    \ i >= 0; i = prev[i]) {\n    out.push_back(i);\n  }\n  std::reverse(out.begin(),\
    \ out.end());\n  for (int i = next[peak]; i >= 0; i = next[i]) {\n    out.push_back(i);\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaximumStrictMountainRetention.hpp
  requiredBy:
  - tests/sequence_transforms/range2_05.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumStrictMountainRetention.hpp
layout: document
title: "\u90E8\u5206\u5217\u524A\u9664\u3067\u4E21\u659C\u9762\u3092\u6301\u3064\u53B3\
  \u5BC6\u306A\u5C71\u5F62\u3092\u6B8B\u3059"
---

任意の位置を削除し、少なくとも一回ずつ狭義増加と狭義減少をする山形列を作る。元の順序を保ち、残す個数を最大化する。

## API

`eez::daily::maximum_strict_mountain_retention(a)`

最長山形を実現する元の添字列。構成できない場合は `nullopt`。 左右の斜面はともに空にできない。重複値・負値を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumStrictMountainRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=maximum_strict_mountain_retention({2,1,1,5,6,2,3,1}); assert(p && p->size()==5);
}
~~~

## 成立する理由

各頂点を終端とする最長の狭義増加部分列と、逆向きに同じ処理を行った狭義減少列を計算する。共通の頂点で長さを足し、頂点の重複分 1 を引く。両側長が 2 以上の最大候補で復元する。

**関連問題：** [LC1671](https://leetcode.com/problems/minimum-number-of-removals-to-make-mountain-array/)
