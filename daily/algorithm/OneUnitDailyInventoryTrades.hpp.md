---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_13.cpp
    title: tests/sequence_transforms/range2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnitDailyInventoryTrades.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUnitDailyInventoryTrades.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneUnitDailyInventoryTrades.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUnitDailyInventoryTrades.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnitDailyInventoryTrades.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct InventoryTradePlan {\n  std::int64_t\
    \ profit;\n  std::vector<int> action;\n};\ninline InventoryTradePlan one_unit_daily_inventory_trades(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using E\
    \ = std::pair<int, int>;\n  std::priority_queue<E, std::vector<E>, std::greater<E>>\
    \ heap;\n  InventoryTradePlan ans{0, std::vector<int>(a.size())};\n  for (int\
    \ i = 0; i < (int)a.size(); ++i) {\n    int p = a[i];\n    if (p < 0) {\n    \
    \  throw std::invalid_argument(\"negative price\");\n    }\n    if (!heap.empty()\
    \ && heap.top().first < p) {\n      auto [q, j] = heap.top();\n      heap.pop();\n\
    \      ans.profit += std::int64_t(p) - q;\n      --ans.action[j];\n      ++ans.action[i];\n\
    \      heap.emplace(p, i);\n    }\n    heap.emplace(p, i);\n  }\n  return ans;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUnitDailyInventoryTrades.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnitDailyInventoryTrades.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct InventoryTradePlan {\n  std::int64_t\
    \ profit;\n  std::vector<int> action;\n};\ninline InventoryTradePlan one_unit_daily_inventory_trades(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using E\
    \ = std::pair<int, int>;\n  std::priority_queue<E, std::vector<E>, std::greater<E>>\
    \ heap;\n  InventoryTradePlan ans{0, std::vector<int>(a.size())};\n  for (int\
    \ i = 0; i < (int)a.size(); ++i) {\n    int p = a[i];\n    if (p < 0) {\n    \
    \  throw std::invalid_argument(\"negative price\");\n    }\n    if (!heap.empty()\
    \ && heap.top().first < p) {\n      auto [q, j] = heap.top();\n      heap.pop();\n\
    \      ans.profit += std::int64_t(p) - q;\n      --ans.action[j];\n      ++ans.action[i];\n\
    \      heap.emplace(p, i);\n    }\n    heap.emplace(p, i);\n  }\n  return ans;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneUnitDailyInventoryTrades.hpp
  requiredBy:
  - tests/sequence_transforms/range2_13.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneUnitDailyInventoryTrades.hpp
layout: document
title: "\u4E00\u70B9\u305A\u3064\u8CFC\u5165\u30FB\u58F2\u5374\u3092\u9078\u3076\u53D6\
  \u5F15\u5217\u306E\u6700\u5927\u5229\u76CA\uFF08\u8907\u6570\u4FDD\u6709\u53EF\uFF09"
---

価格列に対して各日、購入・売却・休みのいずれか一つを選ぶ。一回の売買は一口、空売り不可、同時保有数は無制限として最終利益を最大化する。

## API

`eez::daily::one_unit_daily_inventory_trades(prices)`

最大利益と、各日の操作（購入 `-1`、休み `0`、売却 `1`）。最後の保有数は零。 価格は非負整数。初期保有零、購入の資金制約なし。単一ポジションの売買DPとは異なる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneUnitDailyInventoryTrades.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=one_unit_daily_inventory_trades({1,1,10,10}); assert(p.profit==18 && p.action[0]==-1);
}
~~~

## 成立する理由

各保有数で可能な最大現金を並べると、保有を一口増やす限界費用は昇順になる。価格 $p$ の日を追加する三遷移（売る・不変・買う）は、最安限界費用が $p$ 未満ならその差を受け取ってその枠を $p$ に置換し、さらに $p$ の枠を一つ加える更新に一致する。差を受け取るたび過去の枠の日の操作を一段買い側に、今日を売り側に直すと、保有が負にならない実現列になる。

**関連問題：** [ABC250G](https://atcoder.jp/contests/abc250/tasks/abc250_g)
