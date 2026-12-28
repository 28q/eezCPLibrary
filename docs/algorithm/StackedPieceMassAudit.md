---
title: 樹状に積んだピースの累積重心が支持端の内側かを検算する
documentation_of: ../../daily/algorithm/StackedPieceMassAudit.hpp
---

同記号の四連結成分を一つの等密度格子ピースとする。各ピースが地面か単一の親に支えられる盤で、各部分木の水平重心が支持幅の厳密な内側にあるか求める。

## API

`stacked_piece_mass_audit(board)`。空きはドット。ゲームの離散モデルであって現実の構造解析ではない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StackedPieceMassAudit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("AA");auto z=stacked_piece_mass_audit(b);assert(z.stable&&z.pieces[0].mass==2);
}
~~~
{% endraw %}

## 正当性

ピースごとに下方接触の左右端を記録し、葉から親へ質量とモーメントを加算する。重心を除算せず、左右端×2倍質量との厳密不等式で判定する。

## 計算量・制約

セル数 $V$ に対し時間・空間 $O(V)$。
