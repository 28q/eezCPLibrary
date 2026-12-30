---
title: 二セル幅の向き付き単調移動による格子経路数
documentation_of: ../../daily/algorithm/OneWayPipeTilts.hpp
---

横に並んだ左上2マスのパイプを、後戻りせず右・下・右下の許された向きに押す。四角の角をすり抜けずに右下へ先端を運ぶ手順の総数を求める。

## API

`one_way_pipe_tilts(wall)`。1 は壁。横向きから下、縦向きから右へは動けず、斜め移動には右・下・右下の3マスを空ける。uint64 の部分和を超えると overflow_error。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OneWayPipeTilts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(one_way_pipe_tilts({"000","000","000"})==1);
}
~~~
{% endraw %}

## 正当性

先端位置と直前の向きだけが次の操作を制限する。先端の行列和は必ず増えるため左上からの DP で重複せず数えられる。

## 計算量・制約

時間・空間 $O(HW)$。
