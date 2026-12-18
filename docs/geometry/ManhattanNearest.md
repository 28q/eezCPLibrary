---
title: マンハッタン距離の一括最近点
documentation_of: ../../daily/geometry/ManhattanNearest.hpp
---

固定した点集合と問い合わせ点の列に対して、各問い合わせのマンハッタン距離が最小になる点を求める。

## API

- `manhattan_nearest(sites, queries)`：各問い合わせに対応する `optional<ManhattanNeighbor>` の列。
  結果は `id,distance`。同距離なら点の入力番号が最小のもの。点集合が空なら全要素が `nullopt`。

両方とも `IntPoint` の列で、座標は $[-10^9,10^9]$。距離は符号付き64ビット。重複点も可。

点数 $N$、問い合わせ数 $Q$ に対し、時間 $O((N+Q)\log(N+Q))$、追加領域 $O(N+Q)$。
座標の符号を変えた4方向の走査で、問い合わせ点の左下にある点の $x+y$ の最大値を求める。
