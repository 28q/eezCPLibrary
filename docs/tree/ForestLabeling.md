---
title: 森のラベル割当と固定ラベル別の最小費用 (ForestLabeling)
documentation_of: ../../daily/tree/ForestLabeling.hpp
---

森の各頂点に選べるラベルごとの費用、各辺に両端のラベル組ごとの費用が与えられる。全費用が最小となるラベル割当と、各頂点の各ラベルを固定したときの最小費用を求める。

## 問題例

木状のシステムで各装置のタイプを選ぶ。装置ごとの導入費用と、隣り合う装置の組合せの接続費用を足し、特定の装置だけタイプを指定した場合の最安値も求める。

## API

- `minimum_cost_forest_labeling(unary,edges)`: `unary[v][i]` は頂点 $v$ にラベル $i$ を選ぶ費用。各頂点のラベル数は 1 以上で異なってもよい。
- `ForestLabelEdge{u,v,cost}` の `cost[i][j]` は u に $i$、v に $j$ を選ぶ費用。行列は入力端点順。
- 費用型 `ForestLabelCost` は `optional<int64_t>`。負費用を許し、`nullopt` はその割当を禁止する。
- 戻り値の `cost`・`labels` は最小費用と最適割当。`forced_cost[v][i]` は v のラベルを $i$ に固定した**全体**の最小費用。不可能な固定は `nullopt`、全体が不可能なら関数が `nullopt`。
- 頂点・辺の各費用表で有限な費用の絶対値最大を求め、その総和が `int64_t` に収まること。グラフは無向森に限る。

## 計算量

時間・領域の上界 $O(Q+P)$。
$Q$ は全頂点のラベル数の合計、$P$ は全辺の費用表の要素数の合計です。入力の費用表はコピーしません。 C++20、AVX2 不要です。

辺の両方向について、相手のラベルごとに最安の部分割当を送る。各頂点で不要な枝の寄与を引き、実現不能なメッセージは個数で管理して、固定ラベル別の全体費用を得る。

```cpp
#include "daily/tree/ForestLabeling.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using C = ForestLabelCost;
    const std::vector<std::vector<C>> unary{ {0, 5}, {1, 0} };
    const std::vector<C> row0{0, std::nullopt}, row1{std::nullopt, 0};
    const std::vector<ForestLabelEdge> edges{ {0, 1, {row0, row1} } };
    const auto answer = minimum_cost_forest_labeling(unary, edges);
    assert(answer && answer->cost == 1 && answer->forced_cost[0][1] == 5);
}
```
