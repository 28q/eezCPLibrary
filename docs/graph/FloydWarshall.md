---
title: 全点対最短路・負閉路判定
documentation_of: ../../daily/graph/FloydWarshall.hpp
---

辺長が負でもよい有向グラフに対し、全頂点対の最短距離と経路を求める。到達不能と、負閉路によって距離が下に非有界な場合を区別する。

頂点は $0$ 始まり。辺長は `long long`。平行辺、自己ループ、非連結グラフを扱います。
負閉路の影響があるのは、始点からその閉路に到達でき、閉路から終点まで到達できる対だけです。

## API

- `FloydWarshall(n,edges)`: 有向辺 `FloydWarshall::Edge{from,to,cost}` の列を渡す。
- `size()`：頂点数。空グラフも構築できます。空グラフを含め、頂点対の照会に範囲外の頂点を渡すと `std::out_of_range`。
- `state(u,v)`：`FloydWarshall::State` の `finite`・`unreachable`・`negative_infinity` のいずれか。
- `distance(u,v)`: 有限なら最短距離、それ以外は空の `std::optional`。
- `path(u,v)`: 有限なら最短路の頂点列。有限の同一頂点では `{u}`、有限でないときは空列。

候補距離の和が `long long` の範囲外なら `std::overflow_error`。
  その候補が採用されるかどうかにかかわらず、試した和には表現可能であることが必要です。

## 計算量

頂点数 $N$、辺数 $M$ として、構築 $O(N^3+M)$、領域 $O(N^2)$。
状態と距離は $O(1)$。経路の復元は返す頂点数 $L$ に対し $O(L)$、経路がない場合は $O(1)$。
負閉路を見つけた中継点は距離更新に使わず、その頂点に到達でき、そこからさらに目的地に到達できる頂点対を負の無限大に分類する。

```cpp
#include "daily/graph/FloydWarshall.hpp"
int main() {
    using F=eez::daily::FloydWarshall;
    std::vector<F::Edge> e = { {0,1,2}, {1,2,-1}, {0,2,5} };
    F g(3,e);
    return !(g.distance(0,2)==1 && g.path(0,2).size()==3);
}
```
