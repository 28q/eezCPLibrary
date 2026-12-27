---
title: 三角格子に重ねた同向きの正三角形が覆う釘を数える
documentation_of: ../../daily/algorithm/TriangularNailUnion.hpp
---

上から r 行目に r+1 個の釘がある。頂点 (r,c)、高さ k の三角形は d 段下の列 c から c+d を覆う。複数の三角形が覆う釘の総数を求める。

## API

`triangular_nail_union(rows, triangles)`。要素は {r,c,k}、0 ≤ k、r+k < rows。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TriangularNailUnion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(triangular_nail_union(4,{{0,0,1},{2,1,0}})==4);
}
~~~
{% endraw %}

## 正当性

被覆があと何段続くかの最大値を持つ。上と左上の値を1減らして伝え、現在地を頂点とする三角形も反映すると、非負の釘だけが覆われる。

## 計算量・制約

三角形数 $M$ として時間 $O(N^2+M)$、空間 $O(N+M)$。
