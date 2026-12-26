---
title: 升目に引いた斜線で仕切られる領域を数える
documentation_of: ../../daily/algorithm/SlashFenceRegions.hpp
---

長方形の各セルに右上がりまたは右下がりの対角柵を1本まで設置したとき、長方形内がいくつの領域に分かれるかを求める。

## API

`slash_fence_regions(g)`。空白・スラッシュ・逆スラッシュの3種類。外枠を越えて移動できない。縦横正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SlashFenceRegions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(slash_fence_regions({"/ " ," /"})==3);
}
~~~
{% endraw %}

## 正当性

一セルを上・右・下・左の四つの三角形に分ける。セル内は柵の同じ側にある三角形をつなぎ、共有辺をまたぐ三角形同士もつなぐ。開領域は得られたグラフの連結成分と一致する。

## 計算量・制約

時間 $O(HW\,\alpha(HW))$、領域 $O(HW)$。内部の三角形数は int に収まること。
