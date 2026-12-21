---
title: 多重集合の最小 XOR ペア・最小差ペア
documentation_of: ../../daily/data-structure/DynamicClosestValuePair.hpp
---

非負整数の多重集合と、要素の追加・削除が与えられる。
全体、または閉じた値域に含まれる要素から異なる二つの出現を選び、
XOR の最小値と差の絶対値の最小値を、それぞれ達成する値の組とともに求める。

同じ値の二つの出現を選んでもよい。同値の出現に識別子は付けない。
値の集合を指定する照会であり、元の列の添字区間は扱わない。

## API

- `DynamicClosestValuePair()`：空の多重集合。
- `insert(x,f=1)`：値 $x$ を $f$ 個追加する。総数が `uint64_t` に収まらないときは `overflow_error` を送出し、変更しない。
- `erase(x,f=1)`：値 $x$ を $f$ 個削除する。個数が足りなければ多重集合を変えず `false`。
- `count(x)`、 `size()`：値 $x$ の個数・全体の要素数。
- `all()`：全体の `Result`。 `query(lo,hi)`：閉値域 $[\mathrm{lo},\mathrm{hi}]$ の `Result`。上下逆なら空。
- `Result::count` は対象範囲の要素数。 `xor_pair` と `difference_pair` は最小コストの組。
- 組の `cost` は XOR または絶対差。 `first <= second` の順で値を返す。
  最小値が同じ組が複数ある場合は値の組を辞書順最小にする。二つの出現がなければ `nullopt`。

値・出現数・コストは全て `uint64_t`。構築前の値登録は不要。

## 計算量

現在の異なる値の個数を $D$ とする。
追加、削除、値の個数照会、値域照会は最悪 $O(\log D)$。$D\le1$ では定数時間。
全体照会と総数の取得は $O(1)$、領域 $O(D)$。

ソート順で隣り合う二値だけを候補にする。差の場合、中間に値があればより小さい差が存在する。
XOR の場合、両端が異なる最上位ビットに注目すると、中間の値は両端のどちらかと
そこまでの上位ビットを共有する。その側との XOR は両端の XOR より小さい。
同値が二つ以上なら、その値同士でコストは $0$。

AVL 木の各部分木では、両端値と最良の組を保持する。
連続する値領域を結合するときは、境界をまたぐ一組を追加候補にする。

## Verify

[AtCoder ABC308 G - Minimum Xor Pair Query](https://atcoder.jp/contests/abc308/tasks/abc308_g)
は全体の最小 XOR だけを照会する場合にあたる。
