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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BlockMaximumBroadcast.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockMaximumBroadcast.hpp
  bundledCode: "#line 2 \"daily/algorithm/BlockMaximumBroadcast.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockMaximumBroadcast.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BlockMaximumBroadcast.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct MaximumBroadcastPlan\
    \ {\n  std::int64_t sum;\n  std::vector<int> ends;\n};\ninline MaximumBroadcastPlan\
    \ block_maximum_broadcast(const std::vector<int> &a, int limit) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (limit <= 0) {\n    throw\
    \ std::invalid_argument(\"nonpositive limit\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<std::int64_t> d(n + 1);\n  std::vector<int> prev(n + 1);\n  for\
    \ (int r = 1; r <= n; ++r) {\n    d[r] = std::numeric_limits<std::int64_t>::min();\n\
    \    int mx = std::numeric_limits<int>::min();\n    for (int j = r - 1; j >= std::max(0,\
    \ r - limit); --j) {\n      mx = std::max(mx, a[j]);\n      auto v = d[j] + std::int64_t(mx)\
    \ * (r - j);\n      if (v > d[r]) {\n        d[r] = v;\n        prev[r] = j;\n\
    \      }\n    }\n  }\n  std::vector<int> out;\n  for (int r = n; r; r = prev[r])\
    \ {\n    out.push_back(r);\n  }\n  std::reverse(out.begin(), out.end());\n  return\
    \ {d[n], out};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockMaximumBroadcast.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BlockMaximumBroadcast.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct MaximumBroadcastPlan\
    \ {\n  std::int64_t sum;\n  std::vector<int> ends;\n};\ninline MaximumBroadcastPlan\
    \ block_maximum_broadcast(const std::vector<int> &a, int limit) {\n  if (a.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (limit <= 0) {\n    throw\
    \ std::invalid_argument(\"nonpositive limit\");\n  }\n  int n = static_cast<int>(a.size());\n\
    \  std::vector<std::int64_t> d(n + 1);\n  std::vector<int> prev(n + 1);\n  for\
    \ (int r = 1; r <= n; ++r) {\n    d[r] = std::numeric_limits<std::int64_t>::min();\n\
    \    int mx = std::numeric_limits<int>::min();\n    for (int j = r - 1; j >= std::max(0,\
    \ r - limit); --j) {\n      mx = std::max(mx, a[j]);\n      auto v = d[j] + std::int64_t(mx)\
    \ * (r - j);\n      if (v > d[r]) {\n        d[r] = v;\n        prev[r] = j;\n\
    \      }\n    }\n  }\n  std::vector<int> out;\n  for (int r = n; r; r = prev[r])\
    \ {\n    out.push_back(r);\n  }\n  std::reverse(out.begin(), out.end());\n  return\
    \ {d[n], out};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BlockMaximumBroadcast.hpp
  requiredBy:
  - tests/sequence_transforms/range2_05.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BlockMaximumBroadcast.hpp
layout: document
title: "\u9577\u3055\u5236\u9650\u5185\u306E\u5404\u30D6\u30ED\u30C3\u30AF\u3092\u6700\
  \u5927\u5024\u3067\u5857\u308A\u7DCF\u548C\u3092\u6700\u5927\u306B\u3059\u308B"
---

列を長さ $K$ 以下の非空区間に分け、区間内をその最大値で一括上書きする。最終総和を最大にする分割を求める。

## API

`eez::daily::block_maximum_broadcast(a, limit)`

最大総和と各区間の右端（0 始まり、右端を含まない）。 負値を許す。幅上限が 0 以下なら `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\min(N,K))$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BlockMaximumBroadcast.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=block_maximum_broadcast({1,15,7,9,2,5,10},3); assert(p.sum==84);
}
~~~

## 成立する理由

最後の区間の長さを全て列挙し、伸ばすごとに区間最大値を更新する。その最大値と長さの積が末尾の寄与となり、前方は独立の最適な分割に置き換えられる。

**関連問題：** [LC1043](https://leetcode.com/problems/partition-array-for-maximum-sum/)
