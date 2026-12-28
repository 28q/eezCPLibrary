---
title: 二つ以上の指定長方形に含まれる最大の正方形を構成する
documentation_of: ../../daily/algorithm/PairIntersectionInscribedSquare.hpp
---

平面上の軸平行な長方形を与える。少なくとも二枚の長方形の両方に入る軸平行な正方形で、正の辺長が最大のものを求める。

## API

`pair_intersection_inscribed_square(rects)`。各入力は(x0,y0,x1,y1)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PairIntersectionInscribedSquare.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<SquareHost>a{{0,0,5,4},{2,1,7,5}}; auto z=pair_intersection_inscribed_square(a); assert(z && z->side==3);
}
~~~
{% endraw %}

## 正当性

任意の正方形は少なくとも一対の共通部分にある。二枚の共通部分は長方形なので、その幅と高さの小さい方が最大辺長であり、左下を揃えれば達成可能。

## 計算量・制約

$N$ 枚に対して時間 $O(N^2)$、追加空間 $O(1)$。32bit座標の差は64bitで計算。
