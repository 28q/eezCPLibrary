---
title: DAG の到達可能性と推移簡約
documentation_of: ../../daily/graph/DAGReachability.hpp
---

有向非巡回グラフに対し、指定した頂点対にパスが存在するか判定し、すべての到達関係を保つ最小の辺集合を構成する。

頂点番号は 0 始まり。平行辺は到達可能性に影響しない。始点と終点が同じなら、空のパスにより到達可能とする。

## API

- `DAGReachability(n,edges)`: DAG の有向辺 `(u,v)` の列を渡す。閉路がある場合は例外。
- `reachable(u,v)`、`reachable_count(u)`: 頂点 $u$ から $v$ への到達、または到達可能な頂点数。自分自身を含む。
- `reduction_edges()`: 同じ到達関係を保つ最小の辺集合。重複辺は含まない。

## 計算量

頂点数 $N$、辺数 $M$、簡約後の辺数 $R$、64ビットブロック数 $W=\lceil N/64\rceil$ とする。
構築 $O(N+M\log(2+N)+(N+R)W)$、領域 $O(NW+M)$、到達判定 $O(1)$、到達頂点数 $O(W)$。
到達表を保持するため、頂点数が大きい DAG には適さない。

```cpp
#include "daily/graph/DAGReachability.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {1,2}, {0,2} };
    eez::daily::DAGReachability r(3,e);
    return !(r.reachable(0,2) && r.reachable_count(0)==3 && r.reduction_edges().size()==2);
}
```
