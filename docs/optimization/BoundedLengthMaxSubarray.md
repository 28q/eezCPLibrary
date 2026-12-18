---
title: 長さ制約つき最大部分配列和
documentation_of: ../../daily/optimization/BoundedLengthMaxSubarray.hpp
---

符号付き整数列に対して、長さが指定範囲に入る非空部分配列の和を最大化し、その区間を求める。

## API

- `bounded_length_max_subarray(a, min_length, max_length)`： `{sum,left,right}` を返す。区間は $[\text{left},\text{right})$。同じ和なら `(left,right)` の辞書順が最小の区間を返す。
- 対象区間がなければ `nullopt`。最短長は正、最長長は最短長以上を指定する。

## 制約（適用条件）

- 各接頭辞和と最大の部分配列和は符号付き64ビットで表せること。
- $N$ を列長として時間 $O(N)$、領域 $O(N)$。区間の右端を動かし、許される左端の接頭辞最小値を単調キューで管理する。
