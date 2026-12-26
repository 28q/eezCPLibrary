---
title: 重ならない十字形二枚の面積積を最大化する
documentation_of: ../../daily/algorithm/DisjointCrossProduct.hpp
---

使用可能マスに、中心と同じ長さの上下左右四本の腕から成る十字形を二枚置く。互いにマスを共有せず得られる面積の積の最大値を求める。

## API

`disjoint_cross_product(usable)`。1 は使用可。腕長0の十字も可。各辺60以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointCrossProduct.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(disjoint_cross_product({"111","111","111"})==5);
}
~~~
{% endraw %}

## 正当性

全ての中心から、四方向が使用できる間だけ腕を伸ばして候補を列挙する。二つの十字の交差は縦線分同士、横線分同士、縦横の二通りを調べるだけで判定できる。

## 計算量・制約

列挙した候補を $K$ 個とすると時間 $O(HW+K^2)$、空間 $O(K)$。
