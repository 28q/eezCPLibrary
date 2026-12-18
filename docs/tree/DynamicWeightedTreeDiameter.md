---
title: 辺重みを更新できる木の直径 (DynamicWeightedTreeDiameter)
documentation_of: ../../daily/tree/DynamicWeightedTreeDiameter.hpp
---

非負重み付きの木が与えられる。辺一本の重みを更新しながら、二頂点間の距離の最大値とその端点を求める。

## 問題例

道路網が木で、道路の長さだけが変わる。各更新の後、最も離れた二地点とその距離を答える。

## API

- `DynamicWeightedTreeDiameter(n,edges,root=0)`: 非負重みの無向木を構築する。各辺は `DynamicDiameterEdge{u,v,weight}`。$N=0$ では辺を空、根を $0$ にする。非空木の頂点と根は $[0,N)$。
- `set_edge(id,weight)`: 入力順・$0$ 始まりの辺 ID の重みを置き換える。存在しない ID と負の重みは例外。`diameter()` は `length,u,v` を返し、空の木では `nullopt`。
- 同じ頂点を両端にしてよい。最大距離が同じ組が複数ある場合は一組を返す。辺重みの総和は `LLONG_MAX/4` 以下で、構築時・更新時に検査する。この上限を超える更新は例外になり状態を変えない。

## 計算量

構築 $O(N)$、更新 $O(\log N)$、取得 $O(1)$、領域 $O(N)$。
$N$ は頂点数。辺集合は固定で、辺の追加・削除は扱わない。同じ重みへの更新は $O(1)$。

オイラーツアー上の根からの深さを使う。辺重みの変更は部分木の範囲加算になり、順序付き三点の深さの式の最大値をセグメント木で更新する。

```cpp
#include "daily/tree/DynamicWeightedTreeDiameter.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<DynamicDiameterEdge> edges{ {0,1,5}, {1,2,6}, {1,3,1} };
        DynamicWeightedTreeDiameter d(4,edges);
        assert(d.diameter()->length == 11);
        d.set_edge(2,10);
        assert(d.diameter()->length == 16);
}
```
