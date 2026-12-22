---
title: 重みの大きい順に列挙する区間スケジュール
documentation_of: ../../daily/optimization/KBestIntervalSchedules.hpp
---

重みつきの区間列に対して、互いに交わらない区間の選び方を、総重みの大きい順に最大 $K$ 通り求める。

## API

- `k_best_interval_schedules(intervals,k)`：各区間は `RankedScheduleInterval{start,end,weight}`。結果は総重み `weight` と実施順の元の0始まりの区間番号 `indices`。
- 区間は非空半開区間。接点だけを共有してもよい。空の選択も候補に含め、入力番号の集合が違えば別に数える。同点の順序は未規定。入力が空で $K>0$ なら、総重み0の空スケジュール1件だけを返す。

## 使用例

半開区間 $[0,2)$ と $[2,3)$ は同時に選べる。最良はその2区間、次点は3番目の区間だけ。

~~~cpp
#include "daily/optimization/KBestIntervalSchedules.hpp"
#include <cassert>
#include <cstddef>
#include <vector>

int main() {
    using namespace eez::daily;
    const RankedScheduleInterval intervals[]{ {0,2,4}, {2,3,3}, {1,3,6}};
    const auto r = k_best_interval_schedules(intervals, 2);
    assert(r.size() == 2 && r[0].weight == 7 && r[1].weight == 6);
    assert(r[0].indices == (std::vector<std::size_t>{0,1}));
}
~~~

## 制約（適用条件）

- 時刻・重みは `int64_t`。$K=0$ なら区間を検査せず空の結果を返す。$K>0$ で端点が $l\ge r$ なら `std::invalid_argument`。
  上位を選ぶ比較中に計算した総重みが範囲外なら `std::overflow_error`。実際に返る解の重みだけが範囲内でも十分とは限らない。
- 区間数 $N$、出力される添字数の総和 $L$ として、$N\ge2$、$K>0$ で時間 $O(N\log N+KN+L)$、出力以外の領域 $O(KN)$。$N\le1$ または $K=0$ なら定数時間・領域。

検索例：重ならない区間の上位Kスケジュール、次善の区間選択、k-best weighted interval schedules.
