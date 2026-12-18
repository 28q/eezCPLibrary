---
title: 重み付き区間スケジューリング
documentation_of: ../../daily/optimization/WeightedIntervalScheduling.hpp
---

開始時刻・終了時刻・価値を持つ半開区間の列に対して、互いに重ならない区間の合計価値の最大値と、その選び方を求める。

## API

- `eez::daily::weighted_interval_scheduling(intervals)`：`WeightedInterval{start,end,value}` の `std::vector` を渡す。
- 結果の `value` は最大価値、`indices` は選んだ元の0始まり添字を実施順に並べた列。
- 端点は負でもよい。一つの終了時刻と次の開始時刻が一致しても重ならない。$l\ge r$ の区間には `invalid_argument`。
- 価値は負でもよい。値が0以下の区間は選ばないため、空の選択では価値0になる。最適値が `long long` に収まらなければ `overflow_error`。

## 計算量

区間数 $N\ge2$ で時間 $O(N\log N)$、空間 $O(N)$。$N\le1$ は定数時間・空間。
終了時刻順に、各区間と両立する直前の区間を二分探索する。

~~~cpp
#include "daily/optimization/WeightedIntervalScheduling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const auto schedule = weighted_interval_scheduling({ {-5, 0, 4}, {0, 3, 6}, {-1, 4, 9}});
    assert(schedule.value == 10);
    assert((schedule.indices == std::vector<std::size_t>{0, 1}));
}
~~~
