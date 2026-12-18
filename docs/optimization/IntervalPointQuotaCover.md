---
title: 区間ごとの最低点数を満たす最小整数点集合
documentation_of: ../../daily/optimization/IntervalPointQuotaCover.hpp
---

整数端点の半開区間と各区間で必要な最低点数に対して、全条件を満たす相異なる整数点の集合の最小点数と、その集合を求める。

## API

- `eez::daily::interval_point_quota_cover(quotas)`：`IntervalPointQuota{left,right,minimum}` で区間 $[l,r)$ に少なくとも `minimum` 点を要求する。同じ点は複数の区間で数えられる。
- 結果の `count` は最小点数。`ranges` は選んだ集合を表す、左端昇順で互いに重ならない半開区間の列。連続する区間は結合済みなので、各点を列挙せずに取得できる。
- 端点は `int64_t` 全域、個数は `uint64_t`。$l=r$ は空区間。$l>r$ は `invalid_argument`。
  ある区間の要求数が区間内の全整数点数より大きければ `nullopt` を返し、残りの条件は検査しない。
  条件が空、または全要求数が0の場合は空集合を返す（逆転した区間は不可）。

## 計算量

右端が早い条件から、必要な分だけ未選択の右端側の点を追加する。
条件数 $N>0$ に対し時間 $O(N\log(N+1))$、空間 $O(N)$。選択する点が多くても出力区間数は $O(N)$。

~~~cpp
#include "daily/optimization/IntervalPointQuotaCover.hpp"
#include <array>
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::array quotas{IntervalPointQuota{-3, 1, 2}, IntervalPointQuota{-1, 3, 2}};
    const auto answer = interval_point_quota_cover(quotas);
    assert(answer && answer->count == 2 && answer->ranges.size() == 1);
    assert(answer->ranges[0].first == -1 && answer->ranges[0].second == 1);
}
~~~
