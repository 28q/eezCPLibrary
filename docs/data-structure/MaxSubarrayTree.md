---
title: 区間符号反転と最大・最小部分列和
documentation_of: ../../daily/data-structure/MaxSubarrayTree.hpp
---

整数列への点代入・区間の符号反転が与えられる。各照会区間の非空な連続部分列で、和を最大・最小にする範囲を求める。

## API

- `MaxSubarrayTree(a)`：符号付き64ビット整数列から構築する。
- `set(i,x)`：点代入。`negate(l,r)`：$[l,r)$ 内の全値を符号反転。
- `fold(l,r)`：区間和 `total`、非空の最大・最小部分区間 `maximum/minimum` を返す。空区間は `nullopt`。
- 部分区間は `{sum,left,right}` を持ち、端点は元の配列上の半開区間。

最大・最小が同値の場合は左端が小さいもの、それも同じなら右端が小さいもの。
全ての中間集約と符号反転が符号付き64ビットに収まること。

## 計算量

構築と領域は $O(N)$。点代入・符号反転・照会は $O(\log N)$（$N\ge 2$）。
