---
title: 最小重み頂点分離集合 (MinimumWeightVertexSeparator)
documentation_of: ../../daily/graph/MinimumWeightVertexSeparator.hpp
---

有向グラフ、各頂点の削除費用、削除できない頂点、始点集合と終点集合が与えられる。全ての始点から全ての終点への経路を遮断する、削除費用の総和が最小の頂点集合を求める。

## 問題例

複数の入口から出口へ通じる有向回路が与えられる。保護された中継点を残したまま、最小費用で入口から出口への全経路を遮断する。

## API

- `minimum_weight_vertex_separator(weights, arcs, sources, sinks)`: `weights[v]` は非負費用、`nullopt` は削除禁止。始点・終点は費用の指定に関係なく削除禁止。
- `VertexSeparator::feasible()`: 遮断可能なら真。`cost`、昇順の `removed`、削除後に始点集合から到達できる頂点のビット列 `reachable` を返す。
- 遮断不能なら `protected_path` が始点から終点への削除禁止頂点だけを通る頂点列、他の出力は空または 0。始点と終点を兼ねる頂点は長さ 0 の経路が証拠になる。
- 自己ループと多重辺を許す。無向辺は両向きを入れる。始点列・終点列の重複は同じ一頂点として扱う。遮断可能な場合、削除可能な全頂点の費用合計が `LLONG_MAX - 1` を超えると `std::overflow_error`。削除禁止の経路で遮断不能と確定した場合、この総和は検査しない。

## 計算量

時間 $O(N^2(N+M)+S+T)$、領域 $O(N+M)$（$N\geq 1$）。
$N$ は頂点数、$M$ は辺数、$S,T$ は始点・終点の入力件数（重複込み）。遮断不能な場合は最大流を行わず、時間 $O(N+M+S+T)$。すべて空なら定数時間・領域です。 C++20、AVX2 不要です。

各頂点を入側と出側に分け、その間の辺の容量を削除費用とする。削除可能な全頂点を取り除いても残る経路があれば、遮断不能の証拠になる。

```cpp
#include "daily/graph/MinimumWeightVertexSeparator.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;

        const std::vector<std::optional<long long>> costs{std::nullopt, 4, 2, std::nullopt};
        const std::vector<std::pair<int,int>> arcs{ {0,1}, {1,2}, {2,3} };
        const std::vector<int> sources{0}, sinks{3};
        const auto a = minimum_weight_vertex_separator(costs, arcs, sources, sinks);
        assert(a.feasible() && a.cost == 2 && a.removed == std::vector<int>{2});
}
```
