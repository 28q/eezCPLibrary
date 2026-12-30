---
title: 予算内の選択で三種類の属性別総和の最小値を最大化
documentation_of: ../../daily/algorithm/ThreeNutrientFloor.hpp
---

各食材は価格と栄養の種類一つ、栄養量を持つ。一つの食材は高々一度だけ選べる。 予算を超えずに得られる三種類の合計摂取量の最小値を最大化する。

## API

`three_nutrient_floor(foods,budget)`。`NutrientFood{kind,cost,amount}` で kind は0..2、価格・量・予算・食材数は非負32ビット。価格0可。

~~~cpp
#include "daily/algorithm/ThreeNutrientFloor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<NutrientFood> f{ {0,2,7},{1,1,6},{2,4,5} }; assert(three_nutrient_floor(f,7)==5);
}
~~~

## 正当性と計算量

種類ごとに0/1ナップサックを行い、各予算以下で達成できる最大栄養量の単調表を得る。試す最低量 $v$ に到達する最小費用を各表で下限検索し、三費用の合計で判定する。種類間の食材が独立だからこの費用は同時達成の最小費用。

食材数 $N$・予算 $B$・達成量上限 $V$ に対し時間 $O(N(B+1)+B+\log(V+2)\log(B+2))$、空間 $O(B+1)$。
