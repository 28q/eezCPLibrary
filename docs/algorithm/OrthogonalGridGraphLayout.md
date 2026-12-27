---
title: 与えられた隣接関係が過不足なく長方形格子になる配置を求める
documentation_of: ../../daily/algorithm/OrthogonalGridGraphLayout.hpp
---

無向単純グラフの頂点を一度ずつ置く長方形で、上下左右に隣接する頂点対が入力の辺とちょうど一致するものを求める。

## API

`orthogonal_grid_graph_layout(n,edges)`。辺は0始まり。回転・反転の一意性は要求しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrthogonalGridGraphLayout.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=orthogonal_grid_graph_layout(4,{{0,1},{0,2},{1,3},{2,3}}); assert(p && p->size()==2 && p->front().size()==2);
}
~~~
{% endraw %}

## 正当性

二次元なら隅の次数は2。隅Aから最も近い別の隅Bは一辺の両端であり、幅 W=d(A,B)+1。任意頂点の両隅からの距離和・差で行列座標が一意に決まる。一列なら次数1の端からの距離を使う。最後に全座標の一意性、隣接の向きと辺数を検査し、格子でない入力を誤認しない。

## 計算量・制約

時間 $O((N+M)\log(M+2))$、空間 $O(N+M)$。
