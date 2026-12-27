---
title: 土台につながる緑の三角形をちょうどK段積んだ最大面積
documentation_of: ../../daily/algorithm/StackedFilledTriangles.hpp
---

二値盤で、下に向けて各段が2マスずつ広がる中身の埋まった三角形をK個縦に積む。直下の三角形の頂点を直上の底辺の真下に置くとき、覆える最大面積を求める。

## API

`stacked_filled_triangles(bits,k)`。高さ1も1段の三角形。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StackedFilledTriangles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(stacked_filled_triangles({"010","111","010"},2)==5);
}
~~~
{% endraw %}

## 正当性

各頂点で作れる三角形の最大高は次行3頂点の高さの最小に1を加えた値。最上三角形の高さを決めれば、次の頂点は底辺直下の連続列に限られ、残り段数のDP値の区間最大を足す。段ごとに横方向の区間最大表を前計算する。

## 計算量・制約

時間 $O(KHW(\min(H,W)+\log W))$、空間 $O(HW\log W)$。各辺100以下。
