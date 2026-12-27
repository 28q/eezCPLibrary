---
title: 全ての固定寸法の窓に対する最大値盤と総和
documentation_of: ../../daily/algorithm/WindowMaximumRaster.hpp
---

整数盤と窓の高さ・幅に対し、窓を全ての有効な左上位置へ平行移動したときの最大値を並べた盤と、それらの総和を求める。

## API

`window_maximum_raster(matrix,rows,cols)`。窓が盤より大きければ空盤・総和0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WindowMaximumRaster.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=window_maximum_raster({{4,0,7},{1,2,3}},2,2); assert(v.sum==11 && v.values[0][0]==4);
}
~~~
{% endraw %}

## 正当性

水平の幅だけの最大値を求め、その結果の各列で垂直の高さだけの最大値を求めれば矩形全体の最大に等しい。単調キューの添字は各走査で高々一度しか出入りしない。

## 計算量・制約

時間・空間ともに $O(HW)$。
