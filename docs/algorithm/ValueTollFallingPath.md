---
title: 出発セル値と次の列で通行料が決まる最安降下路
documentation_of: ../../daily/algorithm/ValueTollFallingPath.hpp
---

各行で一つずつセルを選び、最上段から最下段へ進む。訪問セルの値と、直前の値ごとに定められた次の列への通行料の和を最小化する。

## API

`value_toll_falling_path(grid,tolls)`。各セル値は非負。最終行以外の値は tolls の行番号でもある。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ValueTollFallingPath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{0,1},{3,2}}, toll{{5,1},{7,4}}; auto p=value_toll_falling_path(a,toll); assert(p && p->cost==3 && p->columns[1]==1);
}
~~~
{% endraw %}

## 正当性

一つ前の行の最小費用に、元セル値と到着列で指定する通行料、および到着セルの値を加える。最後の移動元を全列試すことで各終点の最適値と親が得られる。

## 計算量・制約

時間 $O(HW^2+TW)$、空間 $O(HW)$。$T$ は通行料表の行数。
