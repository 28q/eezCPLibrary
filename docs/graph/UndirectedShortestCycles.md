---
title: 指定頂点を通る無向最短閉路 (UndirectedShortestCycles)
documentation_of: ../../daily/graph/UndirectedShortestCycles.hpp
---

非負重み付き無向グラフと頂点が与えられる。その頂点を通る単純閉路のうち、重みの総和が最小の閉路を求める。

## 問題例

ある地点から出発し、同じ道路や途中の地点を繰り返さずに出発点へ戻る最短の経路を求める。平行二辺は別々の道路として扱える。

## API

- `UndirectedShortestCycles(n,edges)`: 無向辺 `UndirectedCycleEdge{u,v,weight}` を受け取る。重みは非負の `uint64_t`。
- `through(v)`: 指定頂点を通る最小重みの閉路。重みが同じなら辺数を最小化する。`edge_ids` は入力順の辺 ID、`vertices` は始点を末尾にも含む巡回列。
- 自己ループ一本、異なる平行辺二本も閉路として扱う。同じ辺の往復は閉路ではない。解がないか、最小重みが `uint64_t` に収まらなければ `nullopt`。

## 計算量

構築 $O(N+M)$、一頂点のクエリ $O((N+M)\log M)$、領域 $O(N+M)$。辺数が $1$ 以下なら各照会は $O(N)$。
$N$ は頂点数、$M$ は辺数。指定頂点の各隣接辺ごとに最短路を解く必要はありません。 C++20、AVX2 不要です。

指定頂点を取り除く。元の各接続辺を異なる色の出発点として多始点 Dijkstra 法を実行し、異なる色の領域をつなぐ辺から最短閉路を復元する。

```cpp
#include "daily/graph/UndirectedShortestCycles.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<UndirectedCycleEdge> edges{ {0,1,2}, {0,1,4}, {1,2,3}, {2,0,7} };
        const UndirectedShortestCycles x(3,edges);
        assert(x.through(0)->weight==6 && x.through(0)->edge_ids.size()==2);
        assert(x.through(2)->weight==12);
}
```
