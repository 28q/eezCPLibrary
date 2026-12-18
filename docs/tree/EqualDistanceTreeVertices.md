---
title: 木の二頂点から等距離にある頂点 (EqualDistanceTreeVertices)
documentation_of: ../../daily/tree/EqualDistanceTreeVertices.hpp
---

非負の辺長を持つ木と二頂点が与えられる。二頂点から等距離にある頂点の個数と、それらの頂点の重みの総和を求める。頂点重みは更新できる。

## 問題例

二人が同じ移動距離で到着できる待ち合わせ場所の個数を求める。[Codeforces 519E](https://codeforces.com/problemset/problem/519/E) は辺長が全て 1 の場合。

## API

- `EqualDistanceTreeVertices(n,edges,initial={})`: `TreeLengthEdge` の無向木。辺長は非負で総和は符号付き 64 bit に収まること。初期重みの指定が空なら全頂点の重みは 1。
- `query(u,v)`: 等距離の頂点数 `count` と重み合計 `mass`。`midpoint` は中点に対応する長さ 0 の成分の代表頂点。同じ成分にある二頂点のクエリ（全頂点が該当）と、該当頂点なしの場合は `nullopt`。
- `set_mass(v,w)`: 頂点重みを置き換える。重みとその合計は `uint64_t` の範囲内。辺長の変更は扱わない。

## 計算量

構築 $O(N\alpha(N))$、クエリ $O(\log^2 N)$、重み更新 $O(\log N)$、領域 $O(N)$。
$N$ は元の木の頂点数です。 C++20、AVX2 不要です。

長さ 0 の辺を縮約する。二頂点間のパスの中点が頂点なら、そこから双方へ向かう二方向の成分を除く。中点が正長の辺の内部なら該当する頂点はない。

```cpp
#include "daily/tree/EqualDistanceTreeVertices.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<TreeLengthEdge> edges{ {0,1,3}, {1,2,0}, {2,3,3}, {2,4,5} };
        EqualDistanceTreeVertices x(5,edges);
        assert(x.query(0,3).count == 3);
        x.set_mass(4,12);
        assert(x.query(0,3).mass == 14);
}
```
