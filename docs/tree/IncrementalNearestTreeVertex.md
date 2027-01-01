---
title: 森での頂点の有効化と最寄り有効頂点の検索（追加のみ）
documentation_of: ../../fast/tree/IncrementalNearestTreeVertex.hpp
---

辺重みなしの無向森で頂点に色を付けながら、指定頂点から最も近い色付き頂点と距離を求める。
同距離なら頂点番号が小さい方を返す。色の解除も必要なら [NearestActiveTreeVertex](https://28q.github.io/eezCPLibrary/daily/tree/NearestActiveTreeVertex.hpp.html) を使う。

## 使い方

```cpp
#include "fast/tree/IncrementalNearestTreeVertex.hpp"
#include <cassert>

int main() {
    std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {1,3} };
    eez::fast::IncrementalNearestTreeVertex t(5,edges);
    t.activate(2);
    t.activate(0);
    auto p=t.nearest(3);
    assert(p && p->vertex==0 && p->distance==2);
    assert(!t.nearest(4)); // 孤立点
}
```

## API と計算量

頂点は 0 始まり。初期状態ではすべて無効。構築後に辺は変更できない。

| 操作 | 内容 | 最悪時間 |
| --- | --- | --- |
| `IncrementalNearestTreeVertex(n, edges)` | 頂点数と無向辺の端点対から構築 | $O(N)$ |
| `activate(v)` | 有効化できたら true、すでに有効なら false | $O(\log N)$ |
| `active(v)` | 有効かどうかを返す | $O(1)$ |
| `nearest(v)` | 同じ木の最寄りの有効頂点を `std::optional<Hit>` で返す | $O(\log N)$ |

領域は $O(N)$。重複した有効化は $O(1)$。
`Hit` の `vertex` は頂点番号、`distance` は辺数。同じ木に有効頂点がなければ `std::nullopt`。
空の森も構築できる。負の頂点数・辺数過多・閉路（自己ループ、平行辺を含む）は
`std::invalid_argument`、範囲外の頂点番号は `std::out_of_range`。

## 仕組み

[線形時間の頂点分解](https://28q.github.io/eezCPLibrary/fast/tree/LinearVertexDecomposition.hpp.html) を使う。各中心 $c$ には分解木の部分木に含まれる
有効頂点 $w$ のうち、$(d(c,w),w)$ が辞書順最小のものを記録する。
有効化では自分から分解木の根までこの最小値を更新する。
照会では同じく祖先をたどり、$(d(v,c)+d(c,w),w)$ の辞書順最小を取る。

候補の距離は三角不等式から実際の距離以上になる。最寄りの有効頂点を $w$ とすれば、
分解木での $v,w$ の LCA は元のパス上にあるので、この中心では最適値を達成できる。
距離の計算には元の森の DFS 順を使う Schieber–Vishkin 法を用いる。
部分木内で最下位の 1 の位置が最大の DFS 番号をラベルとし、同じラベルを持つ祖先の鎖をまとめる。
根までの鎖をビット集合で記録して LCA を $O(1)$ で求めるため、祖先ごとの距離表は不要。
