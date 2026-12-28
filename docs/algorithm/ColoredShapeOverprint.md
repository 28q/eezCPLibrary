---
title: 円と正方形の混色印刷から指定点のRGBを求める
documentation_of: ../../daily/algorithm/ColoredShapeOverprint.hpp
---

整数座標の着色円・軸平行正方形を重ねる。いずれかの輪郭上は黒、被覆されなければ白、他は内部図形のRGB成分の平均を四捨五入した色を返す。

## API

`colored_shape_overprint(shapes,x,y)`。circle=trueは中心と半径、falseは左下と一辺。座標±1億、寸法1億以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColoredShapeOverprint.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::array<int,3> c{40,20,0};assert(colored_shape_overprint({{true,0,0,3,c}},0,0)==c);
}
~~~
{% endraw %}

## 正当性

円では中心距離の二乗、正方形では四辺への座標差により内部・輪郭・外部を厳密に区別する。輪郭判定が平均より優先する。

## 計算量・制約

図形数 $N$ につき時間 $O(N)$、空間 $O(1)$。
