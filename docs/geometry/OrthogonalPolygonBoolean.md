---
title: 直交多角形の論理演算と境界輪郭
documentation_of: ../../daily/geometry/OrthogonalPolygonBoolean.hpp
---

軸平行な辺だけを持つ2つの輪郭集合に対して、論理演算後の領域の面積・周長・境界を求める。

## API

- `eez::daily::orthogonal_polygon_boolean(a,b,operation,cell_budget=2000000)`：`a,b` は整数頂点の輪郭の列。`area,perimeter,contours` を返す。
- `OrthogonalBoolean` は `combine`（和）、`intersection`（積）、`difference`（AからBを除く）、`reverse_difference`（BからAを除く）、`symmetric_difference`（片方だけに入る領域）。
- AとBの塗りつぶしは個別に偶奇で定義する。例えば、一方の入力内で2つの輪郭に囲まれる部分は内側とみなさないため、同じ向きで穴を指定できる。
- 輪郭は向き任意。始点を閉じるために繰り返さない。空の輪郭は無視し、それ以外で4頂点未満や長さ0・斜めの辺を含む場合は `invalid_argument`。
- 結果は面積のある成分を正則化した領域。積が点や線分だけなら、面積・周長0、輪郭は空。
- 出力辺の左側に領域がある。輪郭は圧縮格子の辺まで細分され、途中の共線点を含み得る。外周と穴の縁の両方を周長に含める。

座標は `int64_t` 全域。面積または周長が `uint64_t` の上限を超えると `overflow_error`。
全輪郭数を $R$、全頂点数を $N$、相異なるx/y座標からなる圧縮格子のセル数を $S$ とすると、時間 $O(R+N\log(N+1)+S)$、領域 $O(N+S)$。セル数が `cell_budget` を超えれば `length_error`。

## 適用例

「縦横の辺でできた2つの敷地図から、重複部分や差分の境界線を復元する」。

## 使用例

~~~cpp
#include "daily/geometry/OrthogonalPolygonBoolean.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<IntPoint>> a{ { {0, 0}, {2, 0}, {2, 2}, {0, 2}}};
    const std::vector<std::vector<IntPoint>> b{ { {1, 0}, {3, 0}, {3, 2}, {1, 2}}};
    const auto common = orthogonal_polygon_boolean(a, b, OrthogonalBoolean::intersection);
    assert(common.area == 2 && common.perimeter == 6 && common.contours.size() == 1);
}
~~~
