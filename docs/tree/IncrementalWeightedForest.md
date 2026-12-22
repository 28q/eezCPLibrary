---
title: 辺追加で成長する森の距離と直径 (IncrementalWeightedForest)
documentation_of: ../../daily/tree/IncrementalWeightedForest.hpp
---

初めは辺がない無向グラフに、非負長の辺を追加する操作が与えられる。異なる成分を結ぶ辺だけを追加しながら、頂点間距離や各成分の直径を求める。

## 問題例

道路を一本ずつ建設する。建設済みの道路では閉路ができないとき、同じ成分の二地点間の距離や、成分内で最も離れた二地点を問い合わせる。

## API

- `IncrementalWeightedForest(n)`: 頂点 `0..n-1`、初めは全頂点が孤立。
- `link(u,v,length=1)` は異なる成分にだけ非負長の辺を追加し、追加したかを返す。同一成分なら偽。負の長さは `std::invalid_argument`、追加後の成分の辺長合計が符号付き64ビットを超える場合は `std::overflow_error`。いずれも追加は行わない。
- `distance(u,v)` は距離、`kth_on_path(u,v,k)` は辺数で数えたパス上の 0 始まりの頂点。非連結や負の順位を含む順位範囲外では `nullopt`。
- `diameter(v)` は成分の両端と長さ、`farthest(v)` は `v` から最も遠い頂点の一つと距離。`connected(u,v)`、`component_size(v)` も使える。距離が同じ候補間の端点番号順は保証しない。孤立点の直径と最遠距離は 0。無効な頂点番号は `std::out_of_range`。辺の削除・長さ変更は扱わない。

## 計算量

$N\ge2$ で初期化と全追加の合計 $O(N\log^2 N+Q\log N)$、各クエリ $O(\log N)$、領域 $O(N\log N)$。
初期化だけなら $O(N\log N)$。小さい側に $S$ 頂点ある成功追加は $O(S\log N)$。$N$ は頂点数、$Q$ は試した辺追加の回数。空でない森では成功した辺追加は高々 $N-1$ 回。 $N\le1$ での初期化・各照会は定数時間、辺追加の試行が $Q$ 件なら試行全体で $O(Q)$。C++20、AVX2 不要です。

成分を結合するとき、小さい側だけを付け直して二分累乗の表を更新する。新しい直径は旧直径二つと、追加した辺を通る最長パスの最大値。

```cpp
#include "daily/tree/IncrementalWeightedForest.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        IncrementalWeightedForest f(4);
        assert(f.link(0,1,3) && f.link(2,3,7));
        assert(!f.distance(0,3));
        assert(f.link(1,2,5));
        assert(f.diameter(1).distance == 15 && f.kth_on_path(3,0,2) == 1);
}
```
