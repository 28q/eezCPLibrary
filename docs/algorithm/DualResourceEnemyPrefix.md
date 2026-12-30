---
title: 二種の資源消費のいずれかを選んで満たせる最大接頭辞長
documentation_of: ../../daily/algorithm/DualResourceEnemyPrefix.hpp
---

各項に2種類の非負消費量が与えられる。項を先頭から順に処理し、それぞれ対応する2資源のどちらか一方を指定量消費する。各資源の総消費が上限内となる最長接頭辞長を求める。

## API

`eez::daily::dual_resource_enemy_prefix(costs,health,magic)`

最大討伐数と、その時点で実現できる体力・魔力の残量の一例。 費用は `pair<int,int>`（体力、魔力）。費用と資源は非負。小さい方の初期資源 $B$ は200万以下（超過は `length_error`）。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(B+1))$ 時間、$O(B+1)$ 空間。$B=0$ でも各敵の判定が必要。

## 使用例

~~~cpp
#include "daily/algorithm/DualResourceEnemyPrefix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=dual_resource_enemy_prefix({ {5,8},{5,7},{7,5},{99,99} },10,14); assert(p.defeated==3);
}
~~~

## 成立する理由

小さい方の資源をちょうど $j$ 使って到達できる状態のうち、もう一方が最多のものだけを残す。二つの選択肢を次段へ移すだけで、以後不利にならない全状態を保持する。

**関連問題：** [ABC410E](https://atcoder.jp/contests/abc410/tasks/abc410_e)
