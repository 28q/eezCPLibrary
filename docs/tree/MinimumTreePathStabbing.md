---
title: 森の指定パスを覆う最小頂点集合 (MinimumTreePathStabbing)
documentation_of: ../../daily/tree/MinimumTreePathStabbing.hpp
---

無向森と、同じ木の中にある端点の組が複数与えられる。各パスから少なくとも一頂点を含む最小の頂点集合を求める。

## 問題例

指定されたすべての木上の経路が少なくとも一箇所の検問所を通るように、最小数の検問所を設置する。

未被覆パスのうち最小共通祖先が最も深いものを選び、その祖先を追加する。選んだパスは互いに頂点素になる。

## API

`minimum_tree_path_stabbing(n, edges, paths)`: 森の辺と各パスの端点を `pair<int,int>` の列で受け取ります。
`TreePathStabbing{vertices, disjoint_paths}` の `vertices` は最小頂点集合です。
`disjoint_paths` は同じ本数の互いに頂点素な入力パスの ID 列で、解の最小性を示します。
端点が同じ一点パスや重複パスを許します。異なる木を結ぶ端点の組は指定できません。

## 計算量

指定パス数を Q として時間 $O((N+Q)\log(N+2)+Q\log(Q+2))$、領域 $O(N\log(N+2)+Q)$。
頂点数を $N$、辺数を $M$ とします。C++20、AVX2 不要です。

```cpp
#include "daily/tree/MinimumTreePathStabbing.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2}, {2, 3} };
    const std::vector<std::pair<int,int>> paths{ {0, 1}, {1, 3} };
    const auto result = minimum_tree_path_stabbing(4, edges, paths);
    assert(result.vertices.size() == 1 && result.vertices.front() == 1);
}
```
