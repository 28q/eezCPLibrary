---
title: 6枚の正方形を折り上げて立方体の展開図か判定
documentation_of: ../../daily/algorithm/CubeNetFolding.hpp
---

長方形内の塗られた正方形6枚に対し、共有辺で直角に折り上げて重なりのない単位立方体の6面を作れるか求める。

## API

`cube_net_folding(g)`。1は紙、0は余白。6枚でない、辺連結でない、面が重なる、向きが矛盾する場合は false。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CubeNetFolding.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(cube_net_folding({"0100","1111","0100"}));
}
~~~
{% endraw %}

## 正当性

一枚の面の法線と面内の右・下方向を固定すると、隣面の姿勢は共有辺まわりの90度折りにより決まる。符号付き3軸で姿勢を伝播し、同じ面に矛盾する姿勢がなく6法線がすべて異なるとき、単位立方体の各面をちょうど一度覆う。

## 計算量・制約

時間・領域 $O(HW)$。
