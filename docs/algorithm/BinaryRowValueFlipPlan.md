---
title: 行・列反転で各行を二進整数として読んだ総和を最大化する
documentation_of: ../../daily/algorithm/BinaryRowValueFlipPlan.hpp
---

二値盤の任意の行または列を反転できる。左端を最上位ビットとした各行の非負整数の総和を最大化する反転集合と各桁の1の個数を求める。

## API

`binary_row_value_flip_plan(board)`。総和が64bitを超えても桁別結果と手順は正確。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BinaryRowValueFlipPlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("00"); b.emplace_back("10"); auto z=binary_row_value_flip_plan(b); assert(z.score64==5);
}
~~~
{% endraw %}

## 正当性

固定した列反転の下では各行の最上位を1にする方が残り全桁の利得より有利。最上位の列反転は行反転全体への移し替えで不要。その後の各列は独立なので多数側を1にする。

## 計算量・制約

時間 $O(HW)$、空間 $O(H+W)$。
