---
title: K区間の重み付き最大被覆
documentation_of: ../../daily/optimization/MaxCoverageByIntervals.hpp
---

位置ごとの非負重みと候補区間に対して、高々 $K$ 個の区間を選び、その和集合に含まれる重みの合計を最大にする。

## API

- `max_coverage_by_intervals(weights, intervals, k)`：候補は半開区間 `{l,r}`。 `weight` が最適値、`indices` が選んだ元の0始まりの候補番号。
- 重なる位置の重みは一度だけ足す。空区間は無視するが、各候補について $0\le l\le r\le N$ を検査し、違反すると `std::out_of_range`。
  高々 $K$ 個なので、最大被覆重みが0なら空選択を返す。

## 使用例

区間 $[0,2)$ と $[1,3)$ の和集合を選ぶ。重なる位置の重み5は一度だけ数える。

~~~cpp
#include "daily/optimization/MaxCoverageByIntervals.hpp"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>

int main() {
    using namespace eez::daily;
    const std::uint64_t weights[]{2,5,3};
    const std::pair<std::size_t,std::size_t> intervals[]{ {0,2}, {1,3}};
    const auto r = max_coverage_by_intervals(weights, intervals, 2);
    assert(r.weight == 10 && r.indices.size() == 2);
}
~~~

## 制約（適用条件）

- 重みは `uint64_t`。候補が残っていて $K>0$ の場合は、全位置の重みの合計が `uint64_t` を超えると `std::overflow_error`。
  $K=0$ でも候補は検査するが、重みの和は計算しない。重みが負では包含区間を除外できないため適用不可。
- 列長 $N$、候補数 $M$、空区間と他の区間に含まれる候補を除いた後の件数 $R$、$$K'=\min(K,R)$$ として、
  $M\ge2$ では時間 $$O(N+M\log M+K'R)$$、領域 $$O(N+M+K'R)$$。$M\le1$ ではソートは定数時間。

検索例：重なってもよい区間をK個選ぶ、和集合の重みを最大化、maximum weighted interval coverage.
