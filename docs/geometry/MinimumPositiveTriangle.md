---
title: 正の面積が最小となる三角形
documentation_of: ../../daily/geometry/MinimumPositiveTriangle.hpp
---

## 問題

整数座標の点列に対して、入力から3点を選んで作れる正の面積の三角形のうち、最小面積のものを求める。

## API

- `minimum_positive_triangle(points)`：`std::span<const IntPoint>` を渡す。各座標成分の絶対値は $10^9$ 以下（超過は `std::out_of_range`）。同一座標では入力番号が最小のものを代表にする。凸包の頂点に限らず、内部の点も候補になる。
- 結果は `std::optional<MinimumPositiveTriangle>`。`twice_area` は最小面積の2倍を符号付き64ビットで返し、`vertices` は3点の元の0始まり番号（昇順・向きは保証しない）。正の面積を持つ候補がなければ `std::nullopt`。

~~~cpp
#include "daily/geometry/MinimumPositiveTriangle.hpp"
#include <cassert>
int main() {
    const eez::daily::IntPoint points[] = { {0,0}, {2,0}, {0,2}, {1,0} };
    const auto a=eez::daily::minimum_positive_triangle(points);
    assert(a && a->twice_area==2);
}
~~~

## 計算量

入力点数を $N$、異なる点数を $U$ とする。$U<3$ なら点の検査・整列だけを行う。$U\ge3$ の時間は $O(N\log N+U^2\log U)$、追加領域は $O(N+U^2)$。異なる点の対ごとにイベント1件を保持する。イベント数がベクトルの上限を超えると `std::length_error`。

射影軸を半回転させ、同じ射影値になる点のブロックを直線の向きごとに見つける。底辺はブロック内の最短の隣接点対、高さは射影順で直前または直後の別ブロックの点で最小になる。浮動小数点は使わない。

参考：[平面配置による最小面積三角形の考え方](https://geometry.inf.ethz.ch/gca16-9.pdf)
