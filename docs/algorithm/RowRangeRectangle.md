---
title: 各行の値の振幅が上限内となる最大矩形
documentation_of: ../../daily/algorithm/RowRangeRectangle.hpp
---

整数行列と上限 K に対し、含まれる各行で最大値と最小値の差が K 以下となる軸平行部分矩形の最大面積を求める。

## API

`row_range_rectangle(matrix,k)`。K は非負。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowRangeRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(row_range_rectangle({{1,2,7},{9,9,3}},1)==4);
}
~~~
{% endraw %}

## 正当性

各行を左から走査し、最大・最小の単調キューで各右端の有効な最大幅を求める。右端を固定すると行をまたぐ矩形の幅はその行区間の最小幅。幅を高さとみなすヒストグラムの最大長方形で全行区間を調べられる。

## 計算量・制約

時間・空間ともに $O(HW)$。
