---
title: 順序付き二種類の項で一方の連続選択を禁止する最大部分列和
documentation_of: ../../daily/algorithm/RecoveryGateMealSelection.hpp
---

時系列の二種類の値から任意の部分列を選ぶ。一方の種類を選んだ後、次に同じ種類を選ぶまでにはもう一方の種類を少なくとも1つ選ばなければならない。選択値の総和を最大化する。

## API

`eez::daily::recovery_gate_meal_selection(items)`

最大価値と、それを達成する料理の添字の列を返す。 各項は {種別,価値}。0 は回復、1 は要注意、価値は任意の int。何も取らなくてよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、復元込み $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RecoveryGateMealSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=recovery_gate_meal_selection({ {1,5},{1,9},{0,-1},{1,4} }); assert(p.score==12);
}
~~~

## 成立する理由

各料理の直前・直後で注意状態か通常状態かだけを記録する。見送りは状態を残し、回復はどちらからも通常へ、要注意は通常からだけ注意状態へ進める。各状態で最大値と直前の選択を残す。

**関連問題：** [ABC306D](https://atcoder.jp/contests/abc306/tasks/abc306_d)
