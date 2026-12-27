---
title: 各セルを中心とする最大の単色正方形を前計算する
documentation_of: ../../daily/algorithm/CenteredUniformSquareIndex.hpp
---

文字格子の各セルを中心として盤内に収まる、すべて同じ文字からなる最大の軸平行正方形の奇数辺長を求める。前計算後は中心ごとの回答を参照できる。

## API

`centered_uniform_square_index(board)` は辺長の行列を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CenteredUniformSquareIndex.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b(3,std::string(3,'a')); assert(centered_uniform_square_index(b)[1][1]==3);
}
~~~
{% endraw %}

## 正当性

盤外または異色セルと八近傍で接するセルは半径0までしか取れない。これらから同色八近傍で多点BFSした距離が境界までのチェビシェフ距離、すなわち最大半径となる。

## 計算量・制約

前計算時間・空間 $O(HW)$、各参照 $O(1)$。
