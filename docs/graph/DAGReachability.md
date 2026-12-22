---
title: DAG の到達可能性と推移簡約
documentation_of: ../../daily/graph/DAGReachability.hpp
---

有向非巡回グラフに対し、指定した頂点対にパスが存在するか判定し、すべての到達関係を保つ最小の辺集合を構成する。

頂点番号は 0 始まり。平行辺は到達可能性に影響しない。始点と終点が同じなら、空のパスにより到達可能とする。
閉路（自己ループを含む）や負の頂点数は std::invalid_argument、範囲外の頂点は std::out_of_range。

## API

- `DAGReachability(n,edges)`: DAG の有向辺 `(u,v)` の列を渡す。閉路がある場合は例外。
- `reachable(u,v)`、`reachable_count(u)`: 頂点 $u$ から $v$ への到達、または到達可能な頂点数。自分自身を含む。
- `reduction_edges()`: 同じ到達関係を保つ唯一の最小の端点対集合（推移簡約）への const 参照。入力辺番号は返さない。
平行辺は一つにまとめる。返す順序は端点番号の昇順ではありません。辺がなければ空。

## 計算量

頂点数 $N$、辺数 $M$、簡約後の辺数 $R$、64ビットブロック数 $W=\lceil N/64\rceil$ とする。
各頂点の入力出次数を $d_v$ とすると、構築 $O(M+\sum_{v:\,d_v\ge2} d_v\log d_v+(N+R)W)$。

空グラフの構築・保持領域は定数。
出辺を行き先のトポロジカル順に整列するので、平行辺も $d_v$ に含める。
閉路がある場合は到達表を作らず、検出・入力検査に $O(N+M)$ 時間と領域を使います。
構築時の領域は $O(NW+M)$、構築後は $O(NW+R)$。
到達判定は $O(1)$、到達頂点数は $O(W)$。
到達表を保持するため、頂点数が大きい DAG には適さない。

```cpp
#include "daily/graph/DAGReachability.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {1,2}, {0,2} };
    eez::daily::DAGReachability r(3,e);
    return !(r.reachable(0,2) && r.reachable_count(0)==3 && r.reduction_edges().size()==2);
}
```
