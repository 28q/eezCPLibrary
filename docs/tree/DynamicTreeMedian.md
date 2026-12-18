---
title: 需要を更新できる木上の重み付き中央値 (DynamicTreeMedian)
documentation_of: ../../daily/tree/DynamicTreeMedian.hpp
---

木と各頂点の非負需要が与えられる。頂点の需要を更新しながら、全頂点への距離を需要で重み付けした総和が最小となる頂点をすべて求める。

## 問題例

木状の道路網で各地点の利用者数が変わる。利用者全員の移動距離の合計を最小にする施設の候補地点を求める。辺の長さがどれも正なら、最適な頂点の集合は辺長の具体値に依存しない。

## API

- `DynamicTreeMedian(weights,edges,root=0)`: 固定した無向木を構築する。需要は `uint64_t`、総需要も同型の範囲内。
- `set_demand(v,w)`: 頂点 `v` の需要を置き換える。総需要が範囲を超える更新は例外になり、状態を変えない。
- `medians()`: `u,v` を両端とするパス上の頂点がすべて、かつそれだけが最適。総需要 0 なら `all_vertices` が真で全頂点最適（両端は根）。空の木なら `nullopt`。
- `is_median(v)`: 頂点 `v` が最適か。最小の距離総和の値自体は返さない。辺長 0 を許す場合は追加の最適頂点を取りこぼす可能性がある。

## 計算量

構築 $O(N)$、更新 $O(\log N)$、取得 $O(\log^2 N)$、領域 $O(N)$。
$N$ は頂点数。辺集合は固定です。 C++20、AVX2 不要です。

ある頂点を除いたとき、どの連結成分にも全需要の半分を超える需要がなければ最適。部分木の需要を DFS 順の Fenwick 木で保持し、中央の需要順位から最適頂点列の両端を特定する。

```cpp
#include "daily/tree/DynamicTreeMedian.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<std::uint64_t> weights{4,0,4};
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2} };
        DynamicTreeMedian med(weights,edges);
        assert(med.is_median(0) && med.is_median(1) && med.is_median(2));
        med.set_demand(2,5);
        assert(!med.is_median(1) && med.is_median(2));
}
```
