---
title: 表示された桁だけ跳ぶ盤で停止までの最大手数・無限性を判定する
documentation_of: ../../daily/algorithm/DigitJumpBoard.hpp
---

穴と1..9の数字からなる盤の指定セルから、現在の数字の距離だけ上下左右の一方向に跳ぶ。着地が穴または盤外なら終了する。終了手を含めた最大手数、または無限に跳べるかを判定する。

## API

`digit_jump_board(g,start)`。穴は H。初期位置が穴なら0。`nullopt` は無限。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DigitJumpBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(!digit_jump_board({"11"},{0,0}));
    assert(digit_jump_board({"2H"},{0,0})==1);
}
~~~
{% endraw %}

## 正当性

到達できる数字セルだけを列挙し、その遷移の入次数を使ってトポロジカル順に最長距離を伝播する。残った頂点があれば到達可能なサイクルがある。有限の場合、最長の訪問列の長さが停止手を含む手数と一致する。

## 計算量・制約

時間・領域 $O(HW)$。再帰呼び出しは使わない。
