---
title: 二値格子の八近傍個数に依存する同時更新（ライフゲーム）
documentation_of: ../../daily/algorithm/FiniteLifeGeneration.hpp
---

二値長方形の生きたセルは生きた八近傍が2個または3個のときだけ残り、空きセルはちょうど3個のときに生まれる。外側を常に空として次世代の盤面を求める。

## API

`finite_life_generation(g)`。ビット文字列の行配列を値で受け取り、更新した盤を返す。転送時は `std::move` で入力の領域を再利用できる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FiniteLifeGeneration.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((finite_life_generation({"000","111","000"})==Bits{"010","010","010"}));
}
~~~
{% endraw %}

## 正当性

更新中は旧状態を低位ビット、新状態を上位ビットとして同じセルに保持する。全セルを処理し終えてから新状態のみを確定するため、同じ世代内の更新を隣の判定に混ぜない。

## 計算量・制約

時間 $O(HW)$、返す盤以外の追加領域 $O(1)$。幅0では行検査 $O(H)$。
