---
title: 同値四連結成分ごとの面積・周長・境界直線区間数
documentation_of: ../../daily/algorithm/GardenBoundarySections.hpp
---

文字盤の同じ文字で四連結な各区画について、面積、露出辺の長さ、外周と穴を取り囲む最大直線区間の本数を求める。同じ直線上でも離れた柵は別々に数える。

## API

`garden_boundary_sections(g)`。任意の1バイト文字を区画の種類とし、結果は行優先の発見順。穴があればその境界も含める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GardenBoundarySections.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=garden_boundary_sections({"aaa","aba","aaa"});
    assert(a[0].area==8&&a[0].perimeter==16&&a[0].sides==8);
}
~~~
{% endraw %}

## 正当性

各セルの四隅について、両側の直交隣接セルが両方とも区画外なら凸角、両方とも区画内で斜めだけが外なら凹角である。セル辺で作る各境界の折れ曲がりをこれで一度ずつ数えられ、直線柵の本数に一致する。周長は隣が区画外の辺を足す。

## 計算量・制約

時間・領域 $O(HW)$。幅0では行検査 $O(H)$。
