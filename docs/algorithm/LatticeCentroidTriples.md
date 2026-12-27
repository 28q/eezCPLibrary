---
title: 重心が格子点になる三点の選び方
documentation_of: ../../daily/algorithm/LatticeCentroidTriples.hpp
---

整数座標の点列から相異なる三つの入力番号を選び、重心の両座標が整数になる組数を求める。同一直線上の三点も数える。

## API

`lattice_centroid_triples(points)`。重複する座標があっても入力番号で区別する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LatticeCentroidTriples.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(lattice_centroid_triples({{0,0},{1,1},{2,2},{0,1}})==1);
}
~~~
{% endraw %}

## 正当性

重心が格子点である条件は両座標和がそれぞれ3の倍数であること。各点を9種類の剰余対に分類し、剰余対の三つ組を非減少順に列挙する。同種の選び方は二項係数を用いる。

## 計算量・制約

時間 $O(N)$、追加空間 $O(1)$。$N\le10^6$。
