---
title: 障害物盤に置ける同じ大きさの非交差正方形二個を最大化する
documentation_of: ../../daily/algorithm/EqualDisjointClearSquares.hpp
---

利用可能セルだけで埋まった同じ辺長の二つの軸平行正方形を盤内に置く。セルを共有しないという条件で辺長を最大化し、二つの左上座標を求める。

## API

`equal_disjoint_clear_squares(bits)`。1が利用可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualDisjointClearSquares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b(2,std::string(4,'1')); auto z=equal_disjoint_clear_squares(b); assert(z && z->side==2);
}
~~~
{% endraw %}

## 正当性

各セルを左上にした最大の空き正方形をDPする。辺長sで利用可能な左上候補のうち、行の最大と最小、または列の最大と最小の差がs以上なら二枚を分離できる。この条件は辺長について単調。

## 計算量・制約

時間 $O(HW\log(\min(H,W)+1))$、空間 $O(HW)$。
