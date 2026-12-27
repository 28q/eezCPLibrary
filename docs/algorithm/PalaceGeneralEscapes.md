---
title: 象棋の王手局面で黒将が逃げられる合法手を列挙する
documentation_of: ../../daily/algorithm/PalaceGeneralEscapes.hpp
---

象棋の上側九宮に黒将一個、他方の将と車・砲・馬だけの赤駒を置く。王手から逃れる黒将の移動先（駒を取る手と飛将を含む）をすべて求める。

## API

`palace_general_escapes(black,red)`。0始まり10行9列、黒九宮は行0..2・列3..5。赤駒はG,R,C,H。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PalaceGeneralEscapes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<PalacePiece> r; r.push_back({'G',{9,4}}); r.push_back({'R',{5,3}}); assert(palace_general_escapes({0,3},r).empty());
}
~~~
{% endraw %}

## 正当性

到達候補は九宮内の直交隣または同一列を妨げなく見通した相手将。候補点の赤駒を盤から外した後、車・飛将は遮蔽物0、砲は1、馬は馬脚の空きで利きを判定する。

## 計算量・制約

盤の大きさは固定。駒数 $P$ に対して時間 $O(P)$、出力は最大5手。チェック済み終盤局面の専用API。
