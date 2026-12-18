---
title: 挿入削除つきビット列の rank・select
documentation_of: ../../daily/data-structure/DynamicBitVector.hpp
---

ビット列に対してビットの挿入・削除や区間反転を行い、指定ビットの個数や $k$ 番目の出現位置を求める。

## API

- `DynamicBitVector(seed)` または `DynamicBitVector(bits,seed)`：空または初期列から構築。seed は省略可能。
- `insert(i,bit)`：位置 $i$ の前にビットを挿入。$i=N$ なら末尾追加。`erase(i)`：位置のビットを削除し、その値を返す。
- `flip(l,r)`：$[l,r)$ を反転。`get(i)`：点の値。
- `rank(r,bit)`：$[0,r)$ 内の指定ビット数。`select(k,bit)`：指定ビットの $0$ 始まりで $k$ 番目の位置。
  指定ビットの既定は 1。選択対象なしは `nullopt`。

## 計算量

現在の長さ $N$ として、各更新・照会は期待 $O(1+\log N)$。初期構築は期待 $O(N\log N)$。
領域 $O(P)$（$P$ は過去の最大長）。固定 seed に合わせて操作列を作る場合に均衡は保証しない。
