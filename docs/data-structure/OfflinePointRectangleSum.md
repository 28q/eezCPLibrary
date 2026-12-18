---
title: 静的な点集合の長方形和
documentation_of: ../../daily/data-structure/OfflinePointRectangleSum.hpp
---

平面上の重み付きの点と、長方形 $[x_l,x_r)\times[y_l,y_r)$ の列が与えられる。
各長方形に含まれる点の重みの総和を、長方形の入力順に求める。

## API

- `offline_point_rectangle_sum(points,queries)`：点 `WeightedPoint2D<Coord,Sum>{x,y,weight}` と長方形 `QueryRectangle<Coord>{xl,yl,xr,yr}` の各ベクトルを渡す。
- `QueryRectangle` のフィールド順は左下の $x,y$、右上の $x,y$。左端・下端を含み、右端・上端は含みません。
  点の座標が重複すればそれぞれ加算し、幅または高さが $0$ なら答えは $0$。

座標は狭義弱順序の `<` で比較し、座標同士の差は使いません。各軸で端点が逆順でないことが前提。デバッグ時は `assert` で検査し、例外による入力検証は行わない。
点列は値渡しで、コピーを避けるなら `std::move(points)` で渡せます。`Sum{}` はゼロで、加減算および中間の累積値を表せること。負の重みも集計できるが、答えが範囲内でも内部の累積が表現範囲を外れないようにする。

## 計算量

点数 $N$、照会数 $Q$ に対し、時間 $O((N+Q)\log(N+Q+1))$、領域 $O(N+Q)$（$N+Q>0$、座標の比較・コピーと加減算を定数時間とする）。点が空、または非空の照会がなければ、関数内では $O(Q+1)$ で返り点を整列しない。左辺値で渡す点列のコピー費用は別に $O(N)$。
$x$ 軸の順に走査し、$y$ 座標を圧縮した Fenwick 木で集計します。
