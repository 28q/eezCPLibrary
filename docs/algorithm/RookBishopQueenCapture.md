---
title: 味方のルーク・ビショップで静止したクイーンを取る最少手数を求める
documentation_of: ../../daily/algorithm/RookBishopQueenCapture.hpp
---

8×8盤の異なる三セルに味方ルーク、味方ビショップ、静止した目標クイーンを置く。自陣の一駒だけを一手で動かし、駒越えせず目標を取る最少手数と手順を求める。

## API

`rook_bishop_queen_capture(rook,bishop,queen)`。味方同士は捕獲せず、敵は反撃しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RookBishopQueenCapture.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=rook_bishop_queen_capture({0,0},{1,1},{0,7});assert(z.size()==1 && z[0].rook);
}
~~~
{% endraw %}

## 正当性

直接届く味方駒があれば1手。そうでなければ全合法な1手目を試して二手目の直接捕獲を確認する。ルークは二つの直角経由点から到達でき、同一直線上で味方が妨げる場合は先にその駒を線外へ動かせるため二手で足りる。

## 計算量・制約

8×8固定で時間・空間 $O(1)$。
