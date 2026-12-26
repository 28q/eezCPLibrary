---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_01.cpp
    title: tests/sequence_transforms/range2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetNeighborCopyMinimum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetNeighborCopyMinimum.hpp
  bundledCode: "#line 2 \"daily/algorithm/BudgetNeighborCopyMinimum.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetNeighborCopyMinimum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetNeighborCopyMinimum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ budget_neighbor_copy_minimum(const std::vector<int> &a, int k) {\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative copy budget\");\n  }\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"too many points\");\n  }\n  const int n = static_cast<int>(a.size());\n\
    \  if (!n) {\n    return 0;\n  }\n  if (k >= n - 1) {\n    return std::int64_t(n)\
    \ * (*std::min_element(a.begin(), a.end()));\n  }\n  // Row i stores the cheapest\
    \ prefix [0,i) at each available budget.\n  const int ring = k + 2;\n  std::vector<std::vector<std::int64_t>>\
    \ dp(ring, std::vector<std::int64_t>(k + 1));\n  for (int i = 1; i <= n; ++i)\
    \ {\n    auto &row = dp[i % ring];\n    std::fill(row.begin(), row.end(), std::numeric_limits<std::int64_t>::max());\n\
    \    int mn = a[i - 1];\n    for (int used = 0; used <= k && used < i; ++used)\
    \ {\n      mn = std::min(mn, a[i - 1 - used]);\n      const auto amount = std::int64_t(used\
    \ + 1) * mn;\n      const auto &before = dp[(i - 1 - used) % ring];\n      for\
    \ (int b = used; b <= k; ++b) {\n        row[b] = std::min(row[b], before[b -\
    \ used] + amount);\n      }\n    }\n  }\n  return dp[n % ring][k];\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetNeighborCopyMinimum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetNeighborCopyMinimum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ budget_neighbor_copy_minimum(const std::vector<int> &a, int k) {\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative copy budget\");\n  }\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"too many points\");\n  }\n  const int n = static_cast<int>(a.size());\n\
    \  if (!n) {\n    return 0;\n  }\n  if (k >= n - 1) {\n    return std::int64_t(n)\
    \ * (*std::min_element(a.begin(), a.end()));\n  }\n  // Row i stores the cheapest\
    \ prefix [0,i) at each available budget.\n  const int ring = k + 2;\n  std::vector<std::vector<std::int64_t>>\
    \ dp(ring, std::vector<std::int64_t>(k + 1));\n  for (int i = 1; i <= n; ++i)\
    \ {\n    auto &row = dp[i % ring];\n    std::fill(row.begin(), row.end(), std::numeric_limits<std::int64_t>::max());\n\
    \    int mn = a[i - 1];\n    for (int used = 0; used <= k && used < i; ++used)\
    \ {\n      mn = std::min(mn, a[i - 1 - used]);\n      const auto amount = std::int64_t(used\
    \ + 1) * mn;\n      const auto &before = dp[(i - 1 - used) % ring];\n      for\
    \ (int b = used; b <= k; ++b) {\n        row[b] = std::min(row[b], before[b -\
    \ used] + amount);\n      }\n    }\n  }\n  return dp[n % ring][k];\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetNeighborCopyMinimum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_01.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetNeighborCopyMinimum.hpp
layout: document
title: "\u96A3\u306E\u5024\u3092\u30B3\u30D4\u30FC\u3059\u308B\u4E88\u7B97\u5185\u3067\
  \u5217\u306E\u7DCF\u548C\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

整数列に対し、隣り合うどちらかの値をもう一方へコピーできる。高々 $K$ 回の操作後の最小総和を求める。

## API

`eez::daily::budget_neighbor_copy_minimum(a,k)`

最小総和（`int64_t`）。 負の値も使用可能。負の予算は `invalid_argument`。予算が大きい場合にはDPの資源に注意。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $K=0$ は $O(N)$ 時間・$O(1)$ 空間。$1\le K<N-1$ なら $O(NK^2)$ 時間・$O(K^2)$ 空間。$K\ge N-1$ なら $O(N)$ 時間・$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BudgetNeighborCopyMinimum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(budget_neighbor_copy_minimum({3,1,2},1)==4);
}
~~~

## 成立する理由

操作で使った隣接辺の連結成分は連続区間となる。その成分内で到達する値は元の最小値を下回らず、長さ $s$ の成分は少なくとも $s-1$ 回の操作を使用する。逆に最小値を左右へコピーすればこの回数で下限を達成できる。したがって末尾区間の長さと使った予算を列挙する接頭辞DPで十分。

**関連問題：** [CF1969C](https://codeforces.com/problemset/problem/1969/C)
