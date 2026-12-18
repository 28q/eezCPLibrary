---
title: k-core と退化順序
documentation_of: ../../daily/graph/KCoreDecomposition.hpp
---

無向グラフに対し、各頂点のコア番号と、後ろに残る隣接頂点への辺数を退化度以下に抑えた順序を求める。

頂点番号は 0 始まり。自己ループは不可。平行辺はそれぞれ次数に数える。

## API

`k_core_decomposition(n,edges)` に無向辺 `(u,v)` の列を渡す。返り値:

- `core[v]`: 頂点 $v$ が属する最大の $k$-core の $k$。頂点 $v$ を含む誘導部分グラフの最小次数のうち最大の値。
- `order`: 次数バケットから得る退化順序。順序で後ろにある頂点への辺は、各頂点のコア番号以下。
- `degeneracy`: 全頂点のコア番号の最大値。空グラフでは 0。

$k$-core 自体は `core[v] >= k` の頂点を選んで得られる。

## 計算量

頂点数 $N$、辺数 $M$ として時間・領域ともに $O(N+M)$。次数ごとにバケットを分けて頂点を処理する。

```cpp
#include "daily/graph/KCoreDecomposition.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {1,2}, {2,0}, {2,3} };
    auto r=eez::daily::k_core_decomposition(4,e);
    return !(r.degeneracy==2 && r.core[0]==2 && r.core[3]==1);
}
```
