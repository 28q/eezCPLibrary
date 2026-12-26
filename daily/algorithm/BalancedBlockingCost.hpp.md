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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedBlockingCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedBlockingCost.hpp
  bundledCode: "#line 2 \"daily/algorithm/BalancedBlockingCost.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedBlockingCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedBlockingCost.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BlockingCostPlan {\n  std::int64_t limit;\n \
    \ std::vector<int> removed;\n};\ninline BlockingCostPlan balanced_blocking_cost(const\
    \ std::vector<int> &a,\n                                               const std::vector<int>\
    \ &fee) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != fee.size()) {\n    throw std::invalid_argument(\"different lengths\");\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::vector<std::int64_t> prefix(n\
    \ + 1);\n  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0 || fee[i] < 0) {\n\
    \      throw std::invalid_argument(\"negative weight or fee\");\n    }\n    prefix[i\
    \ + 1] = prefix[i] + a[i];\n  }\n  auto solve = [&](std::int64_t x, std::vector<int>\
    \ *parent) {\n    std::deque<std::pair<int, std::int64_t>> q{{-1, 0}};\n    std::int64_t\
    \ cost = 0;\n    for (int i = 0; i <= n; ++i) {\n      while (prefix[i] - prefix[q.front().first\
    \ + 1] > x) {\n        q.pop_front();\n      }\n      if (parent) {\n        (*parent)[i]\
    \ = q.front().first;\n      }\n      cost = q.front().second + (i < n ? fee[i]\
    \ : 0);\n      while (!q.empty() && q.back().second >= cost) {\n        q.pop_back();\n\
    \      }\n      q.emplace_back(i, cost);\n    }\n    return cost <= x;\n  };\n\
    \  std::int64_t lo = 0, hi = prefix.back();\n  while (lo < hi) {\n    auto mid\
    \ = lo + (hi - lo) / 2;\n    if (solve(mid, nullptr)) {\n      hi = mid;\n   \
    \ } else {\n      lo = mid + 1;\n    }\n  }\n  std::vector<int> par(n + 1);\n\
    \  solve(lo, &par);\n  std::vector<int> out;\n  for (int p = par[n]; p >= 0; p\
    \ = par[p]) {\n    out.push_back(p);\n  }\n  std::reverse(out.begin(), out.end());\n\
    \  return {lo, out};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedBlockingCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedBlockingCost.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BlockingCostPlan {\n  std::int64_t limit;\n \
    \ std::vector<int> removed;\n};\ninline BlockingCostPlan balanced_blocking_cost(const\
    \ std::vector<int> &a,\n                                               const std::vector<int>\
    \ &fee) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != fee.size()) {\n    throw std::invalid_argument(\"different lengths\");\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::vector<std::int64_t> prefix(n\
    \ + 1);\n  for (int i = 0; i < n; ++i) {\n    if (a[i] < 0 || fee[i] < 0) {\n\
    \      throw std::invalid_argument(\"negative weight or fee\");\n    }\n    prefix[i\
    \ + 1] = prefix[i] + a[i];\n  }\n  auto solve = [&](std::int64_t x, std::vector<int>\
    \ *parent) {\n    std::deque<std::pair<int, std::int64_t>> q{{-1, 0}};\n    std::int64_t\
    \ cost = 0;\n    for (int i = 0; i <= n; ++i) {\n      while (prefix[i] - prefix[q.front().first\
    \ + 1] > x) {\n        q.pop_front();\n      }\n      if (parent) {\n        (*parent)[i]\
    \ = q.front().first;\n      }\n      cost = q.front().second + (i < n ? fee[i]\
    \ : 0);\n      while (!q.empty() && q.back().second >= cost) {\n        q.pop_back();\n\
    \      }\n      q.emplace_back(i, cost);\n    }\n    return cost <= x;\n  };\n\
    \  std::int64_t lo = 0, hi = prefix.back();\n  while (lo < hi) {\n    auto mid\
    \ = lo + (hi - lo) / 2;\n    if (solve(mid, nullptr)) {\n      hi = mid;\n   \
    \ } else {\n      lo = mid + 1;\n    }\n  }\n  std::vector<int> par(n + 1);\n\
    \  solve(lo, &par);\n  std::vector<int> out;\n  for (int p = par[n]; p >= 0; p\
    \ = par[p]) {\n    out.push_back(p);\n  }\n  std::reverse(out.begin(), out.end());\n\
    \  return {lo, out};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalancedBlockingCost.hpp
  requiredBy:
  - tests/sequence_transforms/range2_09.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedBlockingCost.hpp
layout: document
title: "\u6D88\u53BB\u8CBB\u3068\u6B8B\u5B58\u5404\u9023\u7D9A\u533A\u9593\u548C\u306E\
  \u5927\u304D\u3044\u65B9\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

各点に消去費用と重みがある。いくつかを障壁として消し、費用合計と、消去点を跨がない連続部分の最大重み和の大きいほうを最小化する。

## API

`eez::daily::balanced_blocking_cost(weights, fees)`

最小の上限値と、達成する削除位置。 両列は同長の非負整数列。違反は `invalid_argument`。残る点が無ければ最大和 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 重み和 $W$ として時間 $O(N\log(W+2))$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BalancedBlockingCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=balanced_blocking_cost({3,4,2},{3,4,2}); assert(p.limit==4);
}
~~~

## 成立する理由

上限 $X$ を固定し、最後の削除位置ごとに費用最小値を求める。直前の削除位置は、その間の非負重み和が $X$ 以下である連続した範囲に入る。スライドする最小値を単調キューで持てば各判定は線形。終端を費用 0 の仮想削除とし、費用も $X$ 以下となる最小の上限で親を復元する。

**関連問題：** [CF1918D](https://codeforces.com/problemset/problem/1918/D)
