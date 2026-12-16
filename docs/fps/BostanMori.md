---
title: 線形漸化式の第 K 項（Bostan–Mori）
documentation_of: ../../fast/fps/BostanMori.hpp
---

## API

名前空間は `eez::fps998` です。

`BostanMori(A,Q,K)` は初期 d 項 A と長さ d+1 の分母 Q から、0 始まりの第 K 項を返します。
`Q[0] = 1` で、`Q[i]` は i 項前に掛ける係数の符号を反転した値です。
例えばフィボナッチ数列なら `A = {0,1}`、`Q = {1,-1,-1}` です。
A は空にできません。法は 998244353 です。

## 計算量

K < d なら O(1)。それ以外は NTT で O(d log d log K) 時間、O(d) 領域です。
小さい固定次数では二次時間の積を使います。
