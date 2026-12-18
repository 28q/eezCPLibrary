---
title: 無向グラフの二部彩色・奇閉路の復元
documentation_of: ../../daily/graph/BipartiteColoring.hpp
---

無向グラフに対し、各辺の両端が異なる色になる 2 彩色を求める。
彩色できないときは、その証拠となる奇数長の単純閉路を一つ求める。

## API

`bipartite_coloring(n, edges)`: $0$ 始まりの頂点対の列を受け取ります。辺番号は入力順の $0$ 始まり。非連結・自己ループ・多重辺に対応。

- `bipartite()` が真なら、`color[v]` は $0$ または $1$。各成分の最小番号の頂点は $0$。
  空グラフでも真となり、この場合は `color` も空です。
- 偽なら `color` は空。奇閉路は最短とは限りません。`odd_vertices[i]` から次の頂点（最後なら先頭）への入力辺番号が `odd_edges[i]`。先頭頂点は末尾に繰り返さない。自己ループは長さ 1 の閉路になる。

```cpp
#include "daily/graph/BipartiteColoring.hpp"
int main() {
    std::vector<std::pair<int, int>> e = { {0, 1}, {1, 2}, {2, 0} };
    auto r = eez::daily::bipartite_coloring(3, e);
    return r.bipartite() || r.odd_edges.size() != 3;
}
```

## 計算量

頂点数 $N$、辺数 $M$ に対し、時間・空間ともに $O(N+M)$。
幅優先探索の深さの偶奇で彩色する。同色を結ぶ辺の両端は同じ深さにあるので、
探索木の親を共通祖先まで同時にたどると奇閉路を復元できる。
