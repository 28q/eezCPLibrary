---
title: 無向グラフの大域最小カット
documentation_of: ../../daily/graph/GlobalMinCut.hpp
---

各辺に非負の重みをもつ無向グラフに対し、頂点集合を空でない二群に分け、群をまたぐ辺の重みの和を最小化する。

頂点は 0 始まり。平行辺はそれぞれ寄与し、自己ループはカットの重みには加えません。
  入力検査では自己ループも含めて辺重みが非負であることが必要です。非連結な場合の最小値は 0。
自己ループ以外の全辺重みの和は `long long` に収まる必要があり、超えると `std::overflow_error`。最小カット重み自体が収まる場合も同じです。

## API

`global_min_cut(n,edges)` に `GlobalCutEdge{a,b,weight}` の列を渡す。

- `weight`: 二群をまたぐ辺の重みの最小値。
- `side[v]`: 頂点 $v$ が解の一方の群に入るか。同じ最小値をもつ分け方が複数ある場合、そのうちの一つを返す。

頂点数が 0 または 1 の場合は分割ができないため、`weight = 0` とすべて偽の `side` を返す。
始点・終点を固定した無向グラフの最小カットには、各無向辺を同容量の逆向き有向辺二本にして `MaxFlow` を使います。

## 計算量

頂点数 $N$、辺数 $M$ として、Stoer–Wagner 法で時間 $O(N^3+M)$、領域 $O(N^2)$。

```cpp
#include "daily/graph/GlobalMinCut.hpp"
int main() {
    using namespace eez::daily;
    std::vector<GlobalCutEdge> e = { {0,1,2}, {1,2,3}, {2,0,4} };
    auto r=global_min_cut(3,e);
    return !(r.weight==5 && r.side[0]!=r.side[1]);
}
```
