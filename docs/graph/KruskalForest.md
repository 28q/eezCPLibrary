---
title: Kruskal 法による最小・最大全域森
documentation_of: ../../daily/graph/KruskalForest.hpp
---

重み付き無向グラフに対し、各連結成分を張り、選んだ辺の重みの総和が最小になる森を求める。
重みの順序を逆にすると最大全域森を求める。

## API

`kruskal_forest(n, edges)` に `KruskalEdge{u,v,weight}` の列を渡す。頂点は 0 始まり、重みは符号付き64ビット整数。
`kruskal_forest(n, edges, std::greater<>{})` は最大全域森。比較には狭義弱順序を指定する。符号付き整数の通常の最小・最大総和を求めるなら、重みの大小をそのまま昇順・降順で比較します。異なる重みを同順位とする比較では、入力順で選ぶため通常の最小総和は保証しません。

- `edge_ids`: 採用順の入力辺番号。同じ優先度では入力順を優先する。自己ループ・平行辺・負の重みも扱える。
- `components`: 孤立点を含む連結成分数。返る辺数は $N-\mathtt{components}$。空グラフでは成分数 0。
- 辺数が `INT_MAX` を超えれば `std::length_error`、範囲外の端点は `std::out_of_range`。
- 総重みは返さない。必要な場合は、入力の制約に合わせた整数型で採用辺の重みを加算する。

```cpp
#include "daily/graph/KruskalForest.hpp"
int main() {
    using namespace eez::daily;
    std::vector<KruskalEdge> e = { {0, 1, 8}, {1, 2, -2}, {0, 2, 4} };
    auto f = kruskal_forest(4, e);  // 頂点 3 は孤立点
    return !(f.components == 2 && f.edge_ids == std::vector<int>{1, 2});
}
```

## 計算量

頂点数 $N$、辺数 $M$ に対し、構築は $O(N+M\log M)$ 時間、$O(N+M)$ 空間。
$M\le1$ のときは構築 $O(N)$（空グラフは定数時間）。
既存の Union-Find で、別成分を結ぶ辺だけを採用する。1 辺の強制・禁止の影響まで必要な場合は `SpanningForestSensitivity` を使う。
