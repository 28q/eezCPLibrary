---
title: 固定サイズ長方形の外部にある異なる値の個数
documentation_of: ../../daily/algorithm/WindowPaintExteriorColors.hpp
---

色つきの盤と固定サイズの窓について、窓を任意の位置に置き、その内側をすべて隠す。各配置で見えている異なる色の数を求める。

## API

`window_paint_exterior_colors(g,kh,kw)`。色は任意の32ビット整数。窓は各辺正で盤内に収まるものに限る。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WindowPaintExteriorColors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((window_paint_exterior_colors({{1,1,2}},1,2)==Matrix{{1,1}}));
}
~~~
{% endraw %}

## 正当性

ある色が見えなくなる必要十分条件は、その色の全セルの外接長方形を窓が含むこと。これを満たす窓左上位置の集合も長方形になる。色ごとの長方形に1を加える二次元差分を積分し、全色数から引く。

## 計算量・制約

セル数 $N=HW$、色数 $C$ なら時間 $O(N\log(C+1))$、領域 $O(N)$（出力込み）。
