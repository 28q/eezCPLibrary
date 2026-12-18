---
title: 最小費用の二分マージ木
documentation_of: ../../daily/optimization/HuffmanTree.hpp
---

非負の重み列に対して、各内部節点の重みを子の重みの和としたとき、内部節点の重み和が最小となる二分木を求める。

## API

- `huffman_tree(weights)`：各重みを符号なし64ビット整数で渡す。戻り値の `nodes` は重みと左右の子の番号を持つ。葉の番号は入力順で、子を持たないときは `HuffmanTree::none`。
- `root` は根の番号、`length[i]` は葉 $i$ の深さ、`cost` は各葉の重みと深さの積の総和。
- 空入力では根がなく、葉1個の深さと費用は $0$。重みが同じ候補では節点番号が小さい方を優先する。

## 制約（適用条件）

- 費用が符号なし64ビットに収まらなければ `std::overflow_error`。
- $N\geq2$ で時間 $O(N\log N)$、空間 $O(N)$。
