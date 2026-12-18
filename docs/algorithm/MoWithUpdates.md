---
title: 点代入ありの区間照会を処理する Mo のアルゴリズム
documentation_of: ../../daily/algorithm/MoWithUpdates.hpp
---

初期配列、点代入の列、区間照会 $(l,r,t)$ が与えられる。
各照会に対し、先頭 $t$ 回の点代入を適用した後の区間 $[l,r)$ を集計する。

## API

- `MoPointAssignment<T>{index,value}`：位置に値を代入する操作。
- `TimedRange{l,r,time}`：$0$ 始まりの半開区間と、適用する代入の個数。
- `run_mo_with_updates<T>(initial,changes,queries,state,block_size=0)`：照会を並べ替えて処理する。ブロック長の既定は $\max(1,\lfloor N^{2/3}\rfloor)$ に近い値。

最初に `state` は空区間を表す。
`add_left(i,x)`、`add_right(i,x)`、`remove_left(i,x)`、`remove_right(i,x)` が受け取るのは、現在時刻の値。
時刻移動時に位置 $i$ が区間内にあれば `replace(i,old_value,new_value)` が呼ばれる。巻き戻し時も第 2 引数が変更前、第 3 引数が変更後。
各照会の状態で `answer(index)` が呼ばれる。結果は照会の入力順で保存できる。
処理終了時、区間は右端から要素を除いて空にする。

区間内の頻度・異なる値の個数・頻度の二乗和など、端の増減と内部の一点変更を処理できる統計に使える。
値はコピー可能とし、添字は `int` の範囲内。
点代入がなく端の増減だけでよい場合は `MoOrder` で足りる。

## 計算量

$N$ 要素、$Q$ 照会、$U$ 更新では、並べ替えと準備が $O(N+U+Q\log(Q+1))$、領域が $O(N+U+Q)$。
ブロック長を $B$、区間端が属するブロック数を $L=\lfloor N/B\rfloor+1$ とすると、
区間端は $O(QB+NL)$ 回、時刻は $O(U\min(Q,L^2))$ 回動く。
$U,Q=\Theta(N)$、既定のブロック長では $O(N^{5/3})$ 回の状態操作。
状態と値の操作に要する費用は別に求める。
