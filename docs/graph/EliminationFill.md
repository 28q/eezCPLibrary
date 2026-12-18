---
title: 消去順序を固定したフィル辺の列挙 (EliminationFill)
documentation_of: ../../daily/graph/EliminationFill.hpp
---

無向グラフと頂点の消去順序が与えられる。各頂点を消す直前に残っている隣接頂点どうしを全て結ぶ。新しく必要な辺、各頂点を消す時に残っている隣接頂点、およびその最大個数を求める。

## 問題例

変数を指定順に消去してどの変数間に依存が増えるかを求める。疎行列の記号的 Cholesky 分解や木分解のバッグ構成にも対応する。

## API
- `elimination_fill(order, edges)`: `order` は `0..N-1` の順列。自己ループは無視し、同じ無向辺の重複は一辺として扱う。
- `fill_edges`: 最初のグラフにない追加辺。各組は消去順が早い端点、遅い端点の順。
- `later_neighbors[v]`: 頂点 `v` の消去時に残っている隣接頂点を消去順に並べた列。`v` と合わせると木分解のバッグになる。
- `parent[v]`: 同じ列の先頭、空なら `-1`。`width` はこの順序の最大バッグサイズから 1 を引いた値（空グラフは 0）。

消去順序の最適化はしない。入力が範囲外、または順列でなければ例外。
## 計算量

時間$O((N+M)\alpha(N)+F)$、領域$O(N+M+F)$。
新規辺数を $F$ とする。消去時の隣接は、内部頂点がどちらの端点より早く消える元のパスの存在と同値。後の端点 $v$ の元の隣接点から消去木を上ると、この条件を満たす早い端点だけを列挙できる。各 $v$ について通った頂点には印を付け、重複して訪れない。背景: [Timothy A. Davis, CSparse の記号的分解](https://github.com/DrTimothyAldenDavis/SuiteSparse/blob/dev/CSparse/README.txt)。 C++20、AVX2 不要です。

消去順に頂点を追加する DSU で消去木を構築し、元の辺の端点から親をたどって消去後の隣接頂点を列挙する。

```cpp
#include "daily/graph/EliminationFill.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<int> order{0,1,2,3};
    const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3}, {3,0} };
    const auto answer = elimination_fill(order, edges);
    assert(answer.width == 2);
    assert((answer.fill_edges == std::vector<std::pair<int,int>>{ {1,3} }));
}
```
