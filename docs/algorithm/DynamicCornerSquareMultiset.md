---
title: 点の追加・削除を挟み、指定頂点を持つ軸平行正方形の選び方を数える
documentation_of: ../../daily/algorithm/DynamicCornerSquareMultiset.hpp
---

格子点の多重集合を更新しながら、指定の点を一角とし、残る三角を登録点から一個ずつ選んで正の辺長の軸平行正方形を作る総数を問い合わせる。指定点は集合外でもよい。

## API

`DynamicCornerSquareMultiset` の `add(p)`, `erase(p)`（存在すれば1個消して true）, `count(p)`。登録点は同時に100万個以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DynamicCornerSquareMultiset.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    DynamicCornerSquareMultiset v; v.add({0,1}); v.add({1,0}); v.add({1,1}); assert(v.count({0,0})==1); assert(v.erase({1,0}) && v.count({0,0})==0);
}
~~~
{% endraw %}

## 正当性

指定頂点と同行の別の角を選ぶと、水平辺の長さで残る2点の列が決まり、行は上下の二択。それぞれ3頂点の登録個数の積を加える。各正方形は指定点に対する水平隣点をちょうど一つ持ち、重複計上されない。

## 計算量・制約

異なる登録点数 $N$、問合せ行の異なる列数 $D$ として更新 $O(\log N)$、問合せ $O((D+1)\log N)$、空間 $O(N)$。
