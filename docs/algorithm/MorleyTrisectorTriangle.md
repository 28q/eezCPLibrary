---
title: 隣り合う内角三等分線からモーリーの正三角形を構成する
documentation_of: ../../daily/algorithm/MorleyTrisectorTriangle.hpp
---

非退化な三角形ABCに対し、辺BC,CA,ABの各々に最も近い両端の内角三等分線の交点を順番に求める。

## API

`morley_trisector_triangle(a,b,c)`。時計・反時計どちらの頂点順も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MorleyTrisectorTriangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=morley_trisector_triangle({0,0},{1,0},{0,1});assert(std::abs(std::abs(a[0]-a[1])-std::abs(a[1]-a[2]))<1e-10L);
}
~~~
{% endraw %}

## 正当性

各辺端で、対象辺ベクトルから他辺への符号付き内角の1/3だけ回した半直線を得る。二半直線の交点を外積で決め、辺を巡回して3回繰り返す。

## 計算量・制約

時間・空間 $O(1)$。極端に平らな三角形では数値誤差に注意。
