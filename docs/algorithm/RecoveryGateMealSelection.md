---
title: 回復料理を挟む制約のもとで順序付き料理の総価値を最大化する
documentation_of: ../../daily/algorithm/RecoveryGateMealSelection.hpp
---

食べるか見送るかを順番に選ぶ。注意が必要な料理を取ると、次に同種を取る前に回復料理を食べなければならない。取った料理の価値合計を最大にする。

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
