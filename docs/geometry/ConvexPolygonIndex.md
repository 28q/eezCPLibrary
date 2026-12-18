---
title: 凸包と点の包含・支持辺の問い合わせ (ConvexPolygonIndex)
documentation_of: ../../daily/geometry/ConvexPolygonIndex.hpp
---

整数座標の点集合に対して、照会点の凸包における位置、または指定方向との内積が最大となる頂点・辺を求める。
点の入力順は任意で、索引を照会間で使い回せる。

```cpp
#include "daily/geometry/ConvexPolygonIndex.hpp"

int main() {
    using eez::daily::ConvexPolygonIndex;
    std::vector<ConvexPolygonIndex::Point> points{ {0, 0}, {2, 0}, {2, 2}, {0, 2} };
    ConvexPolygonIndex hull(std::move(points));
    auto edge = hull.support({1, 0});
    if (!edge || edge->first == edge->last) return 1;
    return hull.locate({1, 1}) != ConvexPolygonIndex::Location::inside
        || hull.vertices()[edge->first].x != 2 || hull.vertices()[edge->last].x != 2;
}
```

## API

`eez::daily::ConvexPolygonIndex(std::vector<Point> points)`。
`Point` は符号付き 64 bit の `x,y` を持ちます。
凸包を構築する点の座標は `[-2^60,2^60]` 内で指定し、
超える場合は `std::out_of_range`。入力点数が `INT_MAX` 以上なら `std::length_error`。
問い合わせの座標・方向は符号付き 64 bit 全域を使えます。

- `vertices() const`: 凸包の頂点列。辞書順で最小の頂点から反時計回りに並びます。
  重複・途中の共線点・末尾の始点の繰り返しは含めない。
- `locate(p) const`: `Location::inside`（内部）、
  `Location::boundary`（境界）、`Location::outside`（外部）のいずれかです。
  空の凸包は外部。一点・線分には内部がなく、上にある点は境界と分類する。
- `support(d) const`: 内積が最大となる凸包上の面を
  `std::optional<Face>` で返します。`first == last` は一点、
  異なる場合は反時計回りで隣接する辺の両端。最後の頂点から最初の頂点にまたがるため、`first > last` もあり得る。
  ID は `vertices()` の添字です。空の凸包は `std::nullopt`、
  ゼロ方向では代表として頂点 0 を返します。

例えば正方形に対して方向 `(1,0)` を問い合わせると右辺が、
`(1,1)` では右上の一頂点が返ります。
[Andrew の単調鎖法](https://doi.org/10.1016/0020-0190(79)90072-3)で
凸包を構築し、点の包含は頂点 0 からの扇形、
支持面は辺の外向き法線の角度順を二分探索します。
浮動小数点演算は行いません。

## 計算量

入力点数 $N\ge2$ で構築時間 $O(N\log N)$、一時領域 $O(N)$。
凸包の頂点数を $H$ とすると、保持領域は $O(H)$。$H\ge3$ の照会は $O(\log H)$ 時間、$H\le2$ の照会は定数時間。
GCC / Clang で使える符号付き 128 bit 整数を内部で使い、SIMD は不要です。
