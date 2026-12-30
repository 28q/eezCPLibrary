---
title: 格子正方形の辺接続による座標配置と外接矩形・重複判定
documentation_of: ../../daily/algorithm/EdgeAttachedSquareArtwork.hpp
---

最初の単位タイルを原点に置く。各追加タイルを、以前に置いた任意の一枚の指定辺に接着する。全座標・外枠を求め、同じ位置を使う指示を検出する。

## API

`edge_attached_square_artwork(ops)`。各対は0始まりの親番号と方向0=左,1=下,2=右,3=上。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EdgeAttachedSquareArtwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=edge_attached_square_artwork({{0,0},{0,3}});assert(z&&z->width==2&&z->height==2);
}
~~~
{% endraw %}

## 正当性

既設の親の座標に単位ベクトルを足して次座標を特定する。占有集合で重複を除外し、縦横の極値差に一辺を足したものが外枠。

## 計算量・制約

時間 $O(N\log N)$、空間 $O(N)$。
