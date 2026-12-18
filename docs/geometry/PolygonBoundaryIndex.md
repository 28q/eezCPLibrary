---
title: 多角形の周長・弧長座標・境界最近点
documentation_of: ../../daily/geometry/PolygonBoundaryIndex.hpp
---

周回順の頂点列に対して、境界の長さ、始点から指定距離だけ境界に沿って移動した位置、問い合わせ点から境界までの最近点を求める。

## API

名前空間は `eez::daily::planar`、座標型は `Point`（`std::complex<long double>`）。

- `PolygonBoundaryIndex(points)`：入力順につなぎ、最後の頂点から頂点0へ戻る。始点を末尾には書かない。
  頂点1個は長さ0の辺になるため不可。2頂点の境界は同じ線分の往復。単純多角形であることは検査しない。
- `perimeter()`：周長。空の入力なら0。
- `at(offset)`：頂点0から入力順に弧長 `offset` だけ進んだ点。負の弧長は逆方向に進み、周長を法として巡回する。
  空の入力または非有限の弧長には `invalid_argument`。
- `closest(query)`：境界最近点の座標 `point`、0始まりの辺番号 `edge`、頂点0からの弧長 `offset`、点から境界までの距離 `distance`。
  数値計算上同距離なら最初の辺。入力が空なら `nullopt`。問い合わせ点が内部でも、内部から境界までの距離を返す。

実数演算には `long double` を使う。問い合わせ点は座標と距離計算の途中値が有限な範囲で与える。
構築時に周長の累積和が有限でないか、辺を加えても増加しない場合は `invalid_argument`。

## 計算量

頂点数 $N$ に対し、構築時間・領域は $O(N)$、周長取得は $O(1)$、弧長から座標への変換は $O(\log N)$、最近点照会は $O(N)$。
空の入力の構築・照会は定数時間。

## 使用例

~~~cpp
#include "daily/geometry/PolygonBoundaryIndex.hpp"
#include <array>
#include <cassert>
int main() {
    using namespace eez::daily::planar;
    const std::array<Point, 4> square{Point(0, 0), Point(2, 0), Point(2, 2), Point(0, 2)};
    const PolygonBoundaryIndex boundary(square);
    assert(boundary.perimeter() == 8 && boundary.at(-1) == Point(0, 1));
    const auto hit = boundary.closest(Point(1, 1));
    assert(hit && hit->distance == 1 && hit->edge == 0 && hit->offset == 1);
}
~~~
