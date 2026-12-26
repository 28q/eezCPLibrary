---
title: 帰路で一箇所の休憩食を受け取って許容損失を満たせるか
documentation_of: ../../daily/algorithm/SingleBonusMealReturn.hpp
---

## 問題

帰宅ルートのどこかで一度だけ休憩価値を差し引いてよい。全出発都市について、通常の最短路との差を求める。

## API

`meal_return_savings(n,roads,meals,home)`。`MealRoad{u,v,time}` と `MealStop{city,bonus}` の時刻・報酬は `uint32_t`。一度は食事する条件で、通常最短時間 − 食事込み最良時間を各出発点について符号付き整数で返す。不能なら `nullopt`。

## 計算量

時間 $O((N+M+K)\log(N+M+K))$、空間 $O(N+M+K)$（食事候補数 $K$）。

## なぜ正しいか

まず目的地からの最短時間 $d[v]$ を求める。食事地点 $u$ の初期値を $d[u]-B_u$ として、全地点へ同時に伝播すると結果は $\min_u(d(v,u)+d[u]-B_u)$。初期値は負でも元の道路時間が非負なので優先度順の確定は正当。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleBonusMealReturn.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<MealRoad>e{{0,1,2},{1,2,2},{0,2,3}};std::vector<MealStop>p{{1,4}};
    assert(meal_return_savings(3,e,p,2)[0]==3);
}
~~~
{% endraw %}
