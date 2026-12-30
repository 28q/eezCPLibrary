---
title: 二部グラフの重み付き最小頂点被覆 (BipartiteWeightedVertexCover)
documentation_of: ../../daily/graph/BipartiteWeightedVertexCover.hpp
---

各頂点に非負整数の重みが付いた二部グラフが与えられる。全辺を覆う頂点集合の最小重みと、重み最大の独立集合を求める。

## 問題例

頂点重み付き二部グラフで、各辺の少なくとも一方の端点を含む頂点集合の最小重み和を求める。

## API

- `minimum_weight_bipartite_vertex_cover(left,right,edges)`: 左右の重み列と、左右別々に 0 始まりの端点を受け取る。
- `cover_cost`・`left_cover`・`right_cover`: 最小重みと、その解の頂点 ID。
- `independent_weight`・`left_independent`・`right_independent`: 最大重みと、その解の頂点 ID。
- `edge_packing[i]`: 辺に配った非負整数。各頂点の割当合計はその重み以下で、全辺の割当合計は `cover_cost` と一致する。
  したがって任意の頂点被覆はこの割当総額以上の重みを持つ。平行辺にも入力 ID ごとに割り当てる。
- 平行辺、重み $0$、空の側を許します。頂点重みの総和は `LLONG_MAX` 未満（等しい場合も std::overflow_error）。最小カットに入力辺用の容量「総和+1」を使うため。
負の重みは std::invalid_argument、範囲外の端点は std::out_of_range。各頂点 ID 列はそれぞれ昇順。最適な集合の大きさや辞書順での優先はない。

## 計算量

時間 $O(N^2(N+M))$、領域 $O(N+M)$。
$N$ は左右の頂点数の和に 2 を足した値、$M$ は入力辺数です。辺がない場合も頂点重みを検査し、時間・領域は $O(N)$。 C++20、AVX2 不要です。

頂点重みを容量として最小カットに帰着する。被覆の補集合が最大重み独立集合になる。

```cpp
#include "daily/graph/BipartiteWeightedVertexCover.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<long long> left{4}, right{1, 2};
    const std::vector<std::pair<int,int>> e{ {0, 0}, {0, 1} };
    const auto x = minimum_weight_bipartite_vertex_cover(left, right, e);
    assert(x.cover_cost == 3 && x.independent_weight == 4);
}
```
