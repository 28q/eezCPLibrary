---
title: 二値格子の4近傍連結成分・面積・周長・外接矩形
documentation_of: ../../daily/geometry/GridIslandStats.hpp
---

## 問題

真偽グリッドに対して、上下左右で連結した真の成分を識別し、それぞれの面積・周長・外接枠を求める。

## API

- `grid_island_stats(occupied)`：`labels` はマスごとの成分番号。偽のマスは `GridIslandStats::none`。成分番号は0始まりで、その成分の最初のマスの行・列の辞書順に割り当てる。斜めに接するだけのマスは繋がらない。
- `islands[id]` は `area, perimeter, top, bottom, left, right`。面積はマス数、周長は行列外または偽のマスに面する辺の数で、穴も含む。外接枠は行 $[\texttt{top},\texttt{bottom})$ と列 $[\texttt{left},\texttt{right})$。

入力は長方形の `vector<vector<bool>>`。行幅が揃わなければ `std::invalid_argument`、$4HW$ が符号なし64ビットに収まらなければ `std::length_error`。幅0でも行数分の空のラベル列を返す。

## 計算量

高さ $H$、幅 $W$ に対して、時間・領域は $O(HW)$。幅0なら行ごとの空列を返すので $O(H)$、高さ0なら $O(1)$。

## 適用例

「海と陸の二値地図から島に番号を振り、どの島の海岸線が最も長いかを調べる」。
