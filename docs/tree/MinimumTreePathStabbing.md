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
`TreePathStabbing{vertices, disjoint_paths}` の `vertices` は要素数が最小の頂点集合です。
`disjoint_paths` は同じ個数の互いに頂点素なパスを、$0$ 始まりの入力番号で返します。
各 `vertices[i]` は対応する `disjoint_paths[i]` のパス上の頂点です。どちらの列も貪欲法の選択順で、番号順ではない。LCA の深さが同じパスは入力順に処理する。
一点パスや重複パスを許します。指定パスがなければ両方の列が空だが、森を検査して LCA の表を前処理する。
範囲外の頂点は `std::out_of_range`。別成分の端点対、閉路（自己ループ・平行辺を含む）、負の頂点数や `INT_MAX` の頂点数は `std::invalid_argument`。

## 計算量

指定パス数を $Q$ として時間 $O((N+Q)\log(N+2)+Q\log(Q+2))$、領域 $O(N\log(N+2)+Q)$。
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
