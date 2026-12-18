---
title: 整数点の偏角ソート
documentation_of: ../../daily/geometry/ArgumentSort.hpp
---

整数座標の点列に対して、負の x 軸の直後から反時計回りの順序を求める。

## API

- `ArgumentLess{}`：メンバー `x,y` のある点型に対する比較関数。 `std::sort` などに渡せる。
- `sort_by_argument(points)`：同じ偏角の点の入力順を保って並べ替える。原点の偏角は $0$ とする。
- 偏角の範囲は $(-\pi,\pi]$。各座標は整数で絶対値 $2\times10^9$ 以下。浮動小数点を使わない。

比較は $O(1)$。並べ替えは十分な作業領域があれば $O(N\log N)$（`std::stable_sort`）。
