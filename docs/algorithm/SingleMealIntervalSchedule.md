---
title: 指定区間を高々1点で被覆する選択の重み和最大化
documentation_of: ../../daily/algorithm/SingleMealIntervalSchedule.hpp
---

重み付きの区間が与えられる。任意の時点を選ぶと、その時点を含む区間の重みを得る。各区間が高々1つの選択時点を含むように選び、得られる重み和を最大化する。

## API

`eez::daily::single_meal_interval_schedule(days, visits)`

最大報酬と選ぶ日の昇順リスト。 `MealVisit{left,right,reward}` は 0 始まり半開区間、非空・非負報酬。入力域の違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 日数 $D$、対象数 $N$ に対して時間・領域 $O(D+N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SingleMealIntervalSchedule.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=single_meal_interval_schedule(4,{ {0,2,4},{1,3,6},{3,4,2} }); assert(p.reward==12);
}
~~~

## 成立する理由

日に $i$ を選ぶとその日の報酬は活動中の重み合計、次に選べるのは同じ日にいた対象のうち一番遅い退場日以降。$i$ を選ばない場合と比較すれば十分である。差分列で報酬、開始日ごとの最大右端の累積最大で禁止終了日を求める。

**関連問題：** [CF1932F](https://codeforces.com/problemset/problem/1932/F)
