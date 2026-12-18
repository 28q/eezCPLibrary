---
title: 削除と置換ができるオンライン直線最小値
documentation_of: ../../daily/data-structure/OnlineDeletableLineMinimum.hpp
---

番号付きの直線 $y=ax+b$ の集合に、直線の追加・置換・削除が与えられる。
各照会の座標 $x$ に対し、指定した番号範囲にある直線のうち値を最小にするものを求める。

## API

- `OnlineDeletableLineMinimum(ids,block)`：直線番号は $0$ 以上 `ids` 未満。全番号が空の状態から始める。既定の `block=0` は平方根程度のブロック幅。
  初期直線をまとめて指定する `OnlineDeletableLineMinimum(initial,block)` では、各番号に `optional<Line>` を渡す。
- `set(id,{slope,intercept})`、`erase(id)`、`get(id)`：直線の追加・置換、削除、取得。空の番号の削除は `false`。
- `minimum(l,r,x)`、`minimum(x)`：番号の半開区間または全体で最小の直線を `{id,line,value}` で返す。値が同じなら小さい番号を選ぶ。
- `size()`、`capacity()`：現在ある直線数と番号の上限。

傾き・切片・照会座標は符号付き 64 ビット整数。照会座標や傾きの事前登録は不要。
最小値が符号付き 64 ビットに収まらない場合は `Hit::value` だけが `nullopt`。最小の直線番号と係数はその場合も正しい。
範囲に直線がない場合や空区間では `Hit` 自体が `nullopt`。ID が範囲外、または区間の端点が範囲外・逆順なら `std::out_of_range`。
時間順を後からまとめられる場合は、座標を登録する Li Chao 木と時間分割も候補になる。

## 計算量

番号容量を $N$、ブロック幅を $B$、照会範囲の長さを $L$ とする。
空からの構築・領域 $O(N)$、初期直線付きの構築 $O(N\log(B+1))$、直線の追加・削除・置換 $O(B)$、
照会 $O(1+\min(B,L)+\lfloor L/B\rfloor\log(B+1))$。
$L<B$ の短い照会では、含まれる番号だけを調べるため $O(1+L)$。
ブロック内の下側包絡を傾き順で管理し、勝つ直線が切り替わる最初の整数座標を商と余りから求める。
傾き $a>c$ の二直線 $ax+b,cx+d$ では、後者に切り替わる境界は
$(a-c)x\ge d-b$ を初めて満たす整数（同値で後者の番号が大きいなら狭義不等式）。
二つの差を符号と絶対値で扱うので、比較に係数と照会座標の積を作る必要はない。
