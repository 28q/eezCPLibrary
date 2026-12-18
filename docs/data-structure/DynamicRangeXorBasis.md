---
title: 点更新つき区間部分集合 XOR 基底
documentation_of: ../../daily/data-structure/DynamicRangeXorBasis.hpp
---

非負整数列と、要素の置換・区間照会が与えられる。
区間内の添字部分集合を選んで作れる XOR の集合から、最小・最大値、昇順の第 $k$ 値、
指定値未満の種類数を求める。指定値を作る添字部分集合の個数も、2 の指数として求める。

区間外の要素は使わない。空集合の XOR は $0$ とする。
同値の要素も異なる添字なら、部分集合の選び方を別に数える。

## API

- `DynamicRangeXorBasis<UInt>(values, block_size)`：値列から構築する。 `UInt` は符号なし整数型で、 `bool` は対象外。
- `set(i,x)`：第 $i$ 要素を置換する。 `get(i)`：第 $i$ 要素。 `size()`：列の長さ。
- `query(l,r)`：半開区間 $[l,r)$ に対する `Basis` を値で返す。空区間も可。
- `basis.rank()`：部分集合 XOR が張る二元線形空間の次元。異なる値は $2^{\mathrm{rank}}$ 種類。
- `basis.contains(x)`： $x$ が作れるか。
- `basis.minimum(seed)`、 `basis.maximum(seed)`：各部分集合 XOR に `seed` を XOR した結果の最小・最大値。
- `basis.kth(k,seed)`：同じ結果の異なる値を昇順に並べた $0$ 始まり第 $k$ 値。範囲外なら `nullopt`。
- `basis.count_less(x,seed)`：同じ結果のうち $x$ 未満の異なる値の個数。
- `basis.multiplicity_exponent(x,seed)`：結果が $x$ になる部分集合の個数が $2^d$ なら $d$、作れなければ `nullopt`。

`seed` の既定値は $0$。更新前に取得した `Basis` は更新の影響を受けない。
全ビットが自由でも、最小値側から `UInt` が表せる全ての順位を問い合わせられる。
部分集合自体は復元しない。要素数の増減や区間一括更新には非対応。

## 計算量

型のビット数を $W$、ブロック幅を $S$、ブロック数を $M=\lceil N/S\rceil$ とする。既定値は $S=W$。

- 構築 $O(NW+MW^2)$、領域 $O(N+(M+1)W)$。
- 点置換・区間基底の取得 $O(SW+W^2\log(M+1))$。
- 取得済み基底に対する次元照会 $O(1)$、その他の照会 $O(W)$。

ブロックの両端は直接消去し、完全なブロックの基底は木で合成する。
上位ビットから見て基底にそのビットを切り替えるピボットがあれば、
その桁を固定したときの候補数は半分になる。順位照会はこの二分を使う。
