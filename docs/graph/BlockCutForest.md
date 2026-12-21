---
title: 二重連結成分・関節点・1頂点削除後の連結性
documentation_of: ../../daily/graph/BlockCutForest.hpp
---

無向グラフに対して、頂点二重連結成分と、指定した一頂点を除いた後の連結性を求める。
平行辺は扱えますが、自己ループは受け付けません。孤立点は 1 頂点、橋は 2 頂点の成分になります。

## API

`eez::daily::BlockCutForest(n, edges)` で構築します。
頂点番号は `0..n-1`、辺は `std::span<const std::pair<int,int>>` で渡します。
辺数は `int` に収まる必要があります。末端の頂点番号が範囲外なら `std::out_of_range`、
負の頂点数や自己ループは `std::invalid_argument` です。

- `blocks()`：二重連結成分ごとの頂点列。頂点列の順や成分の並びは未規定。内部の列への読み取り専用参照を返す。
- `edge_blocks()`：入力した各辺に対して、その辺が含まれる `blocks()` の添字を返す。辺の入力順に対応する内部配列への読み取り専用参照。
- `incidence_edges()`：元の頂点 $v$ と、それを含む成分 $i$ を `(v,n+i)` で結んだ森の辺列です。
  関節点だけでなく、元グラフのすべての頂点を含む形式です。
- `components()`：構築したグラフ全体の連結成分数。
- `is_articulation(v)`：頂点 v の削除で連結成分数が増えるかを返します。
- `components_without(v)`：頂点 v と接続辺を除いた残りのグラフ全体の連結成分数。
- `connected_without(u, v, removed)`：指定の1頂点を除いた場合の u と v の連結性。
  照会は毎回元のグラフから独立に行います。u または v が削除点なら `false`。$u=v$ で削除対象でなければ `true`。三つの頂点を事前に検査するため範囲外は `std::out_of_range`。

```cpp
#include "daily/graph/BlockCutForest.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {0, 1}, {1, 2} };
    const eez::daily::BlockCutForest forest(4, edges); // 3 は孤立点
    assert(forest.components() == 2);
    assert(forest.is_articulation(1) && forest.components_without(1) == 3);
    assert(!forest.connected_without(0, 2, 1));
    assert(forest.connected_without(0, 2, 3));
    assert(forest.edge_blocks()[0] == forest.edge_blocks()[1]);
}
```

## 計算量

前処理時間・領域は $O(N+M)$。DFS は再帰を使いません。
`components()`、`is_articulation`、`components_without` は $O(1)$。`incidence_edges()` は $O(N+M)$。
`connected_without` は削除点 $x$ の切断される DFS 子部分木の数を $S_x$ として $O(\log S_x)$。異なる元成分の頂点対、端点自体の削除、削除点が別成分の場合は定数時間。切断される子部分木が $1$ 個以下なら連結性判定も定数時間。
`low[child] >= tin[x]` を満たす子の DFS 部分木は、x の削除でそれぞれ別の成分になります。
部分木の区間を二分探索し、区間外の頂点は同じ残り側として判定します。

参考：[Tarjan, Depth-First Search and Linear Graph Algorithms](https://doi.org/10.1137/0201010)。
検証：[Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components)（成分の頂点列）。
