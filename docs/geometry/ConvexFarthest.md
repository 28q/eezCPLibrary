---
title: 狭義凸多角形の全頂点の最遠点
documentation_of: ../../daily/geometry/ConvexFarthest.hpp
---

巡回順の狭義凸多角形に対して、各頂点からユークリッド距離が最大の頂点の添字を求める。

## API

`eez::daily::convex_farthest_vertices(points)` は、各頂点の最遠頂点の0始まり添字を入力順の `std::vector<std::size_t>` で返す。距離は返さない。
`points` は `std::span<const ConvexFarthestPoint>` で、座標は符号付き64ビット整数です。
3点以上なら異なる頂点からなる狭義凸多角形を、時計回りまたは反時計回りに渡してください。
先頭を末尾に繰り返さず、辺上の途中の共線点を除く。凸性の検査・頂点の並べ替え・凸包の構築はしない。

同距離なら、照会頂点の直後から入力の巡回方向に進んで最初に出会う最遠点を返す。単純な「入力添字最小」ではない。
0点では空、1点では自分自身、2点では互いの添字を返します。
距離比較は浮動小数点を使わず、2座標の差の二乗和を129ビット相当で比較します。
GCC / Clang の128ビット整数拡張を使います。

```cpp
#include "daily/geometry/ConvexFarthest.hpp"
#include <cassert>
#include <cstddef>
#include <vector>

int main() {
    const std::vector<eez::daily::ConvexFarthestPoint> square{ {0, 0}, {2, 0}, {2, 2}, {0, 2} };
    assert((eez::daily::convex_farthest_vertices(square) == std::vector<std::size_t>{2, 3, 0, 1}));
}
```

## 計算量

時間・出力込み空間は $O(N)$。頂点列を添字上で2周分に広げ、行 i では `i < j < i+n` の列を
距離で比較します。有効範囲の左側に `j-i`、右側に −1 の補助値を置くと、全単調性を保ちます。
凸四角形で交差する対角線と辺を三角不等式で比較することが、距離の大小関係の根拠です。
実際の行列を作らず、`daily/algorithm/Smawk.hpp` で最大列を求めます。

検証：[All Furthest Neighbors of a Convex Polygon](https://judge.yosupo.jp/problem/all_furthest_neighbors)。
