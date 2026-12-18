---
title: 森の費用付き支配頂点集合 (WeightedForestDomination)
documentation_of: ../../daily/tree/WeightedForestDomination.hpp
---

各頂点の選択費用と、被覆が必要な頂点、選択を強制・禁止する頂点が与えられる。指定頂点が選択済みかその隣にあるようにし、総費用を最小化する。

## 問題例

拠点の設置費用と設置可否が異なる木状の道路網で、各指定集落の場所か隣に拠点を置く最小費用を求める。

## API

- `minimum_weight_forest_domination(vertices,edges)`: 頂点列と無向森の辺を受け取る。
- `ForestDominationVertex{cost,must_be_covered,site}`。被覆要否の既定は真、設置ルールの既定は `DominationSite::Free`。
- `site` は `Required`（必ず選ぶ）、`Forbidden`（選べない）も指定可能。選べない頂点も隣の頂点から被覆できる。
- `WeightedForestDomination{cost,selected}`: 最小費用と選んだ頂点 ID の昇順列。不可能なら `nullopt`。
- 費用は符号付き 64 ビットで、絶対値の総和が `int64_t` に収まること。被覆距離は辺数 0 または 1。

## 計算量

時間 $O(N+M)$、領域 $O(N+M)$。
$N,M$ は頂点数・辺数です。森の根や頂点の番号付けは任意です。 C++20、AVX2 不要です。

根を選ぶ状態、根の条件を部分木の中で満たす状態、根の被覆を親に委ねる状態を比較する。対応する子の状態から選んだ頂点を復元する。

```cpp
#include "daily/tree/WeightedForestDomination.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<ForestDominationVertex> vertices{ {4}, {1}, {3} };
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2} };
    const auto result = minimum_weight_forest_domination(vertices, edges);
    assert(result && result->cost == 1 && result->selected == std::vector<int>{1});
}
```
