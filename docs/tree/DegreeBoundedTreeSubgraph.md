---
title: 森の次数制約付き最適辺選択 (DegreeBoundedTreeSubgraph)
documentation_of: ../../daily/tree/DegreeBoundedTreeSubgraph.hpp
---

重み付き無向森と各頂点の選択次数の上下限が与えられる。すべての上下限を満たす辺部分集合の重みの総和を最大化または最小化する。

## 問題例

各拠点に最低・最高何本の回線を残すかが決まっている木状の回線候補から、費用の最も小さい構成を求める。

## API

- `degree_bounded_tree_subgraph(bounds,edges,objective)`: 各頂点の `TreeDegreeBounds{lower,upper}` と `TreeDegreeEdge{u,v,weight}` を渡す。
- `TreeDegreeObjective::Maximize` が既定。`Minimize` も指定できる。
- `DegreeBoundedTreeSubgraph{weight,edges,degree}` は最適値、選んだ入力辺 ID の昇順列、各頂点の選択次数。
- 妥当な森と次数上下限に解がなければ `nullopt`。例えば孤立頂点の下限が正なら実現不能。孤立頂点の上限は 0 を超えてもよい。
  負の下限、上限が下限未満、森でない入力は std::invalid_argument。範囲外の辺端点は `std::out_of_range`。選択しない辺も含め、全辺の重みの絶対値総和が `int64_t` に収まらなければ `std::overflow_error`。空の森なら費用 0、選択辺と次数列は空。
- 頂点ごとの上限だけで総重みを最大化する場合は [ABC259 F](https://atcoder.jp/contests/abc259/tasks/abc259_f) に対応。

## 計算量

時間 $O(N+M+\sum_v d_v\log(d_v+2))$、領域 $O(N+M)$。
$N,M$ は頂点数と辺数、$d_v$ は元の次数です。全域性・連結性は要求しません。 C++20、AVX2 不要です。

親への辺を選ぶかどうかを状態にする。子への辺を追加する場合と省く場合の最適値の差を並べ、必ず必要な辺を先に取り、残りを次数範囲内で最適に選ぶ。

```cpp
#include "daily/tree/DegreeBoundedTreeSubgraph.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<TreeDegreeBounds> rules{ {0, 1}, {1, 1}, {0, 1} };
    const std::vector<TreeDegreeEdge> edges{ {0, 1, 4}, {1, 2, -2} };
    const auto selected = degree_bounded_tree_subgraph(rules, edges, TreeDegreeObjective::Minimize);
    assert(selected && selected->weight == -2 && selected->edges == std::vector<std::size_t>{1});
}
```
