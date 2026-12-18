---
title: 整数点の偏角ソート
documentation_of: ../../daily/geometry/ArgumentSort.hpp
---

整数座標の点列に対して、偏角 $(-\pi,\pi]$ の昇順で並べる。下半平面から始まり、負の $x$ 軸が最後になる。

## API

- `ArgumentLess{}`：メンバー `x,y` のある点型に対する比較関数。 `std::sort` などに渡せる。同じ方向では距離・入力添字による比較を行わず、同値とする。
- `sort_by_argument(points)`：同じ偏角の点の入力順を保って並べ替える。原点は正の $x$ 軸上の点と同値。戻り値はなく、`std::vector<Point>&` をその場で整列する。
- 偏角の範囲は $(-\pi,\pi]$。各座標は整数で、絶対値 $2\times10^9$ 以下。範囲を検査せず、浮動小数点も使わない。

比較は $O(1)$。点数 $N\ge2$ の整列は、`std::stable_sort` が十分な作業領域を確保できれば $O(N\log N)$ 回、できない場合は上界 $O(N(\log N)^2)$ 回の比較。
