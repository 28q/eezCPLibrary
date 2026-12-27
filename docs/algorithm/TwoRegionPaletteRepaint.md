---
title: 指定した形と背景を異なる単色にする最少変更を求める
documentation_of: ../../daily/algorithm/TwoRegionPaletteRepaint.hpp
---

三色盤と形を示す0/1マスクに対し、形の内側を一色、外側を別の一色で統一する最少変更数を求める。奇数正方形のY字マスクを生成する関数も備える。

## API

`two_region_palette_repaint(a,mask)`、`letter_y_stencil(n)`。値は0,1,2。マスク内は1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoRegionPaletteRepaint.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{0,1,0},{1,0,1},{1,0,1}}; assert(two_region_palette_repaint(a,letter_y_stencil(3)).edits==0);
}
~~~
{% endraw %}

## 正当性

内側・外側ごとに元の各色の数を数える。異なる色の6組をすべて試すと、塗り替えないセル数は内側の内色と外側の外色の個数の和である。

## 計算量・制約

時間 $O(HW)$、集計だけなら補助空間 $O(1)$。Y字マスク作成は $O(N^2)$。
