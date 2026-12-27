---
title: 体積の重ならない格子直方体の接触相手と面積を求める
documentation_of: ../../daily/algorithm/CuboidFaceContacts.hpp
---

整数座標の互いに内部が重ならない直方体に対し、正の面積で接する直方体の組と、その接触面積を求める。辺・点だけの接触は除外する。

## API

`cuboid_face_contacts(boxes)`。型は `eez::daily::AxisAlignedBox3{xl,xr,yl,yr,zl,zr}`。正体積を要求し、包囲箱の単位セルは400万以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CuboidFaceContacts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    using B=eez::daily::AxisAlignedBox3; auto p=cuboid_face_contacts(std::vector<B>{{0,1,0,2,0,3},{1,2,0,2,0,3}}); assert(p.size()==1 && p[0].area==6);
}
~~~
{% endraw %}

## 正当性

各単位ボクセルを直方体番号で塗る。軸の正方向だけを各一回調べ、異なる番号が向かい合う単位面をその組の面積に加える。全ての面をちょうど一回見る。

## 計算量・制約

包囲箱のボクセル数 $V$、接触ペア数 $P$、直方体数 $N$ として時間 $O(N+V\log(P+2))$、空間 $O(V+P)$。
