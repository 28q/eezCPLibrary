---
title: DAG の最小頂点素パス被覆
documentation_of: ../../daily/graph/DAGPathCover.hpp
---

有向非巡回グラフに対し、各頂点がちょうど一つのパスに含まれるような、有向パスの最小本数とそのパス列を求める。

頂点番号は 0 始まり。並行辺を許す。長さ 0 のパス（単独の頂点）も使える。
二つのパスで同じ頂点を使ったり、元のグラフにない辺を通ったりすることはできない。

## API

`minimum_dag_path_cover(n,edges)` に有向辺 `(u,v)` を渡す。

- `paths`: 最小本数の、互いに頂点素なパスを頂点列で返す。
- `path_of[v]`: 頂点 $v$ が属するパスの番号。
- `next_edge[v]`: パス次頂点への入力辺番号。終端では `-1`。

## 計算量

頂点数 $N$、辺数 $M$ として時間 $O((N+M)\sqrt{N})$、領域 $O(N+M)$。
頂点の左右コピー間で、元の辺に沿った最大マッチングを得る。各頂点に高々一つずつ入辺・出辺を選ぶため、選ばれた辺は DAG 上の頂点素パスになる。

```cpp
#include "daily/graph/DAGPathCover.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {1,2} };
    auto r=eez::daily::minimum_dag_path_cover(4,e);
    return !(r.paths.size()==2 && r.path_of[0]==r.path_of[1]);
}
```
