---
title: DAG の最小頂点素パス被覆
documentation_of: ../../daily/graph/DAGPathCover.hpp
---

有向非巡回グラフに対し、各頂点がちょうど一つのパスに含まれるような、有向パスの最小本数とそのパス列を求める。

頂点と入力辺の番号は 0 始まり。平行辺を許す。長さ 0 のパス（単独の頂点）も使える。
空グラフの結果はすべて空。自己ループを含む閉路、負の頂点数は std::invalid_argument、
範囲外の端点は std::out_of_range。頂点数が `INT_MAX` に達するか、辺数が `INT_MAX` を超える入力は、二部マッチング側の上限を超えます。
二つのパスで同じ頂点を使ったり、元のグラフにない辺を通ったりすることはできない。

## API

`minimum_dag_path_cover(n,edges)` に有向辺 `(u,v)` を渡す。

- `paths`: 最小本数の、互いに頂点素なパスを頂点列で返す。
- `path_of[v]`: 頂点 $v$ が属するパスの番号。
- `next_edge[v]`: パス次頂点への入力辺番号。終端では `-1`。

## 計算量

頂点数 $N$、辺数 $M$ として時間 $O((N+M)\sqrt{N})$、領域 $O(N+M)$。
頂点の左右コピー間で、元の辺に沿った最大マッチングを得る。選んだ辺は閉路を作らず、各頂点の入出次数が高々 1 なので頂点素パスに分かれる。
マッチングのサイズを $K$ とすると答えは $N-K$。到達可能なら直接辺がなくてもよい鎖分割とは異なる。

```cpp
#include "daily/graph/DAGPathCover.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {1,2} };
    auto r=eez::daily::minimum_dag_path_cover(4,e);
    return !(r.paths.size()==2 && r.path_of[0]==r.path_of[1]);
}
```
