---
title: ラベル重複を起こさない原点中心の正方形に入る点を最大化する
documentation_of: ../../daily/algorithm/UniqueLabelSquareRadius.hpp
---

座標とラベルを持つ点列を与える。原点中心で軸平行な閉正方形に、同じラベルの点が二つ入らないよう半辺長を決める。同時に入る境界点を分離せず、最大個数を求める。

## API

`unique_label_square_radius(points,labels)`。ラベルは整数。半辺0も許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UniqueLabelSquareRadius.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=unique_label_square_radius({{0,1},{2,0},{0,2}},{3,4,4}); assert(z.ids.size()==1 && z.first_bad==2);
}
~~~
{% endraw %}

## 正当性

ラベルごとの二番目に小さいチェビシェフ距離が、そのラベルの重複が初めて起こる半径。これらの最小値より小さい距離をすべて採用すれば最大となる。

## 計算量・制約

$N$ 点、異なるラベル数 $D$ として時間 $O(N\log(D+1))$、空間 $O(N)$。
