---
title: 各頂点の削除による連結成分の変化 (VertexDeletionImpact)
documentation_of: ../../daily/graph/VertexDeletionImpact.hpp
---

頂点に非負の質量を持つ無向多重グラフが与えられる。各頂点を一つだけ削除した場合について、分裂した成分のサイズと質量、残る最大成分、新たに分離する頂点対数を求める。

## 問題例

通信拠点一つが停止する場合をすべて比較し、孤立する地域の規模や、停止前に通信できたのに通信できなくなる端末ペア数を調べる。

## API

- `vertex_deletion_impact(n,edges,vertex_mass={})` は各削除頂点の結果を頂点 ID 順に返す。質量を省略するか空列を渡すとすべて 1。空でなければ長さは $N$。自己ループ・平行辺を許す。
- `pieces` は削除点の元の成分から残った非空成分の `{size,mass}` の列。順序は未規定。影響のない他成分を含まない。
- `remaining_components`・`largest_remaining`・`largest_remaining_mass` は、影響のない成分も含めたグラフ全体の残存成分数・最大サイズ・最大質量。
- `newly_separated_pairs`: 削除前は連結、削除後は非連結な、残った異なる頂点の順序なし対の数。削除点自身は含めない。
- 削除前の全頂点の質量の総和が `uint64_t` を超えると `std::overflow_error`。頂点が残らなければ最大サイズ・質量は 0。

## 計算量

時間・領域 $O(N+M)$。
$N,M$ は頂点数・辺数。各 DFS 木辺は削除結果の片を高々一つ作るため、全 `pieces` の長さの和は $O(N)$ です。特定二頂点の削除後連結性には `BlockCutForest` を使えます。 C++20、AVX2 不要です。

DFS の lowlink で、親頂点を消すと独立する子部分木を見つける。各片の頂点数と質量を積み上げ、残り側と影響を受けない連結成分も加味する。

```cpp
#include "daily/graph/VertexDeletionImpact.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2}, {1, 3} };
    const auto impact = vertex_deletion_impact(4, edges);
    assert(impact[1].remaining_components == 3 && impact[1].newly_separated_pairs == 3);
}
```
