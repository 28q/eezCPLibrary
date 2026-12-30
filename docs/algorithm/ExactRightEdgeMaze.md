---
title: 右上と右下を結ぶ K 頂点の格子単純路の構成
documentation_of: ../../daily/algorithm/ExactRightEdgeMaze.hpp
---

長方形の右上と右下を端点として、ちょうど K マスを一度ずつ通る四近傍路を構成する。経路上の連続マス間だけを開けば、枝のない迷路になる。

## API

`exact_right_edge_maze(h,w,k)`。マス数には両端を含む。1行で端点が一致するときは長さ1だけが可能。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExactRightEdgeMaze.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=exact_right_edge_maze(3,3,9); assert(p && p->size()==9 && p->front()==(Cell{0,2}));
}
~~~
{% endraw %}

## 正当性

縦一列の H マスが最短で、二部性から増分は偶数に限られる。二行を対にして左右へ往復することで、各対に0から W−1組の余分な二マスを加えられる。奇数高さの末尾三行でさらに長い場合は、上段を左端まで進み、下二段を横断する途中に幅2の折り返しを入れる。これで面積以下の可能な偶数増分を全て実現する。

## 計算量・制約

時間・出力空間 $O(K)$。盤の積は int の範囲。
