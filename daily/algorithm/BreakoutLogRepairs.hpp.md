---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_04.cpp
    title: tests/sequence_transforms/range2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BreakoutLogRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BreakoutLogRepairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/BreakoutLogRepairs.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BreakoutLogRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BreakoutLogRepairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ breakout_log_repairs(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < -1) {\n      throw std::invalid_argument(\"negative day\
    \ record\");\n    }\n  }\n  int n = static_cast<int>(a.size()), inf = n + 1;\n\
    \  std::vector<int> dp(n + 1, inf), ans(n + 1, -1);\n  dp[0] = 0;\n  if (n ==\
    \ 0) {\n    ans[0] = 0;\n    return ans;\n  }\n  for (int k = 1; k <= n; ++k)\
    \ {\n    std::vector<int> nx(n + 1, inf);\n    for (int j = k - 1; j < n; ++j)\
    \ {\n      if (dp[j] != inf) {\n        int cost = dp[j];\n        for (int i\
    \ = j; i < n; ++i) {\n          cost += a[i] != -1 && a[i] != i - j;\n       \
    \   nx[i + 1] = std::min(nx[i + 1], cost);\n        }\n      }\n    }\n    dp.swap(nx);\n\
    \    ans[k] = dp[n];\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BreakoutLogRepairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BreakoutLogRepairs.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ breakout_log_repairs(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < -1) {\n      throw std::invalid_argument(\"negative day\
    \ record\");\n    }\n  }\n  int n = static_cast<int>(a.size()), inf = n + 1;\n\
    \  std::vector<int> dp(n + 1, inf), ans(n + 1, -1);\n  dp[0] = 0;\n  if (n ==\
    \ 0) {\n    ans[0] = 0;\n    return ans;\n  }\n  for (int k = 1; k <= n; ++k)\
    \ {\n    std::vector<int> nx(n + 1, inf);\n    for (int j = k - 1; j < n; ++j)\
    \ {\n      if (dp[j] != inf) {\n        int cost = dp[j];\n        for (int i\
    \ = j; i < n; ++i) {\n          cost += a[i] != -1 && a[i] != i - j;\n       \
    \   nx[i + 1] = std::min(nx[i + 1], cost);\n        }\n      }\n    }\n    dp.swap(nx);\n\
    \    ans[k] = dp[n];\n  }\n  return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BreakoutLogRepairs.hpp
  requiredBy:
  - tests/sequence_transforms/range2_04.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BreakoutLogRepairs.hpp
layout: document
title: "\u30EA\u30BB\u30C3\u30C8\u5F8C\u306E\u7D4C\u904E\u6642\u523B\u5217\u3092\u6574\
  \u5408\u3055\u305B\u308B\u6700\u5C0F\u8A02\u6B63\u6570\uFF08\u30EA\u30BB\u30C3\u30C8\
  \u56DE\u6570\u5225\uFF09"
---

各日には直近のリセット日からの経過日数が記録されている。初日は必ずリセットするとして、回数 $K$ ごとの最小訂正数をすべて求める。

## API

`eez::daily::breakout_log_repairs(records)`

添字 $K$ にちょうど $K$ 回リセットする最小訂正数。達成不能は $-1$。 -1 は未記録で自由。他の負値は `invalid_argument`。空列では答え `[0]`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^3)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BreakoutLogRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=breakout_log_repairs({0,1,0,1}); assert(p[1]==2 && p[2]==0 && p[4]==2);
}
~~~

## 成立する理由

最後のリセット日を $j$ と決めると、それ以後に要求される記録は $0,1,\ldots$ で固定される。各 $j$ ごとに終点を伸ばしながら訂正数を加算し、リセット数が一つ少ない接頭辞の最適値に足す。

**関連問題：** [USACO 2018 February Gold Taming the Herd](https://usaco.org/index.php?page=viewproblem2&cpid=815)
