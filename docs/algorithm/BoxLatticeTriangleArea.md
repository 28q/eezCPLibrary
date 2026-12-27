---
title: 長方形内に指定の面積をもつ格子三角形を構成する
documentation_of: ../../daily/algorithm/BoxLatticeTriangleArea.hpp
---

横幅W・高さHの閉長方形に含まれる三つの格子点を選び、三角形の面積の二倍を正整数Aに一致させる。

## API

`box_lattice_triangle_area(w,h,a)`。戻り値の `Cell` は行y、列x。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoxLatticeTriangleArea.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=box_lattice_triangle_area(5,3,13); assert(v && (*v)[2].c==2 && (*v)[2].r==3);
}
~~~
{% endraw %}

## 正当性

有向二倍面積は各頂点の各座標について一次なので極値は箱の隅で取り、最大はWH。A≤WHなら t=⌈A/W⌉ とし、(0,0),(W,1),(Wt−A,t) の行列式がAになる。

## 計算量・制約

時間・空間 $O(1)$。辺長は非負の32bit整数、二倍面積は64bit整数。
