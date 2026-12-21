---
title: 挿入削除つきビット列の rank・select
documentation_of: ../../daily/data-structure/DynamicBitVector.hpp
---

ビット列に対してビットの挿入・削除や区間反転を行い、指定ビットの個数や $k$ 番目の出現位置を求める。

## API

- `DynamicBitVector(seed)` または `DynamicBitVector(bits,seed)`：空または `std::vector<bool>` から構築する。seed は省略可能。
- `insert(i,bit)`：現在の位置 $i$ の前にビットを挿入して後ろをずらします。$i=N$ なら末尾追加。
  `erase(i)`：現在の位置のビットを削除し、その値を返します。`size()` は現在の長さ。
- `flip(l,r)`：$[l,r)$ を反転。`get(i)`：点の値。
- `rank(r,bit)`：$[0,r)$ 内の指定ビット数。`select(k,bit)`：指定ビットの $0$ 始まりで $k$ 番目の位置。
  指定ビットの既定は $1$。`rank(0,bit)` は $0$、`rank(size(),bit)` は列全体の個数。
  指定順位が存在しない `select` は `nullopt` で、範囲外の位置・区間の指定は `std::out_of_range`。添字は $0$ 始まりで、挿入以外の点操作は $[0,N)$。`erase` の返り値は反転後の現在のビット。

## 計算量

現在の長さを $N$ とすると、ランダムな優先度のモデルで木をたどる操作は期待 $O(\log N)$（$N\le1$ では定数時間）。挿入時の節点配列と削除時の再利用リストの拡張は償却。初期構築は期待 $O(N\log N)$。$N\le1$ の構築は定数時間。
領域 $O(P)$（$P$ は過去の最大長）。木が偏った場合の一操作は最悪 $O(N)$。空の反転、`rank(0,bit)`、存在しない順位の `select` は定数時間。固定 seed を知る相手に対する均衡は保証しません。
