---
title: 各来訪区間を一回まで給餌し合計報酬を最大化する
documentation_of: ../../daily/algorithm/SingleMealIntervalSchedule.hpp
---

各対象は決まった期間に滞在し、一回だけ給餌されると報酬を得る。日を選ぶとその日に滞在中の全対象へ給餌する。同じ対象への二回給餌を禁止して報酬合計を最大にする。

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
