---
title: 任意長の上昇だけ開始料が掛かる格子の最安経路を求める
documentation_of: ../../daily/algorithm/UpwardActivationGridRoute.hpp
---

各横辺の両向き費用と下辺の片向き費用を与える。上方向だけ、連続距離Dの移動を開始料Aと一歩料Bの合計A+BDで行えるとき、始点から終点までの最小費用を求める。

## API

`upward_activation_grid_route(right,down,s,t,start,unit)`。rightはH×(W−1)、downは(H−1)×W。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UpwardActivationGridRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(2,std::vector<int>(1,7)), b(1,std::vector<int>(2,3));
    assert(upward_activation_grid_route(a,b,{1,0},{0,1},2,3)==12);
}
~~~
{% endraw %}

## 正当性

通常層から上昇層に開始料を払い、上に一マス進むたびに一歩料を払う。無料で通常層に抜けられるので、任意長の上昇と層内経路が費用を保って対応する。

## 計算量・制約

$V=HW$ として時間 $O(V\log V)$、空間 $O(V)$。各費用は非負の32bit整数。
