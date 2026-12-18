---
title: 過去の版から分岐できる直線・線分最小値
documentation_of: ../../daily/data-structure/PersistentLiChao.hpp
---

照会座標が事前に与えられる。任意の過去版に直線や横座標区間を制限した線分を加えて新しい版を作り、指定版の指定座標で値を最小または最大にする直線を求める。

## API

- `PersistentLiChao(xs,maximize)`：全照会座標を登録。既定は最小化、初期版番号は 0。
- `add_line(v,f)`：版 $v$ に `Line{a,b,id}` を追加し、新しい版を発行する。
- `add_segment(v,l,r,f)`：新しい版の $x\in[l,r)$ にだけ線を追加。`add_index_segment(v,l,r,f)` は整列・重複除去後の座標の添字範囲を使う。
- `query(v,x)`：登録済み座標で `{value,id}`。該当線なしは `nullopt`、同値は小さい ID を優先。

評価の積 $a x$ と和 $a x+b$ の両方が符号付き64ビットに収まること。登録座標区間の両端で検査し、違反時は例外。
未登録座標そのものは照会できない。

## 計算量

登録座標数 $N\ge 2$ で照会と直線追加は $O(\log N)$、線分追加 $O(\log^2 N)$。各追加のノード数も同じ上界。
構築は入力座標の整列を含む。
