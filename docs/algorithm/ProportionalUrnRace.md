---
title: 引いた色を一個ずつ補充し、どれかが上限になるまでの期待回数を求める
documentation_of: ../../daily/algorithm/ProportionalUrnRace.hpp
---

三色の玉から一個を等確率で引き、戻すとともに同色をもう一個入れる。各色の初期個数と共通の終了上限 $H$ が与えられる。 どれかの色が $H$ 個以上になるまでの期待抽選回数を返す。

## API

`proportional_urn_race(count,limit)`。上限は1..150。当初到達なら0、全色空なら `nullopt`。

~~~cpp
#include "daily/algorithm/ProportionalUrnRace.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(proportional_urn_race({2,0,0},5)==3.L);
}
~~~

## 正当性と計算量

上限に達した状態の残り回数は0。未到達状態では1回に色 $i$ が増える確率が現在の個数 $a_i/\sum_j a_j$ なので、各遷移先の期待値の重み付き和に1を足す。各軸の個数が減る順に計算し、最初の軸は2面のみ保持する。

時間 $O(H^3)$、空間 $O(H^2)$。
