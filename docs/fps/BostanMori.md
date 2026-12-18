---
title: 線形漸化式の第 K 項（Bostan–Mori）
documentation_of: ../../fast/fps/BostanMori.hpp
---

## 問題

法 $998244353$ 上の線形漸化式の初期項と係数に対して、0始まりの指定項を求める。

## API

名前空間は `eez::fps998` です。

`BostanMori(A,Q,K)` は初期 d 項 A と長さ d+1 の分母 Q から、0 始まりの第 K 項を返します。
`Q[0] = 1` で、`Q[i]` は i 項前に掛ける係数の符号を反転した値です。
例えばフィボナッチ数列なら `A = {0,1}`、`Q = {1,-1,-1}` です。
`A,Q` は `std::vector<eez::fps998::mint>`、`K` は `std::uint64_t`。$d=|A|>0$、長さ $d+1$ の `Q` と定数項1が前提。誤った形状や定数項を安全に検査する API ではない。

x86 の AVX2・BMI・BMI2・LZCNT・POPCNT 対応を前提とする。非対応CPUに切り替える経路はない。移植性を優先する場合は daily の `RationalFunctionCoefficient` または `LinearRecurrence` を使う。

## 計算量

$K<d$ なら定数時間。$K\ge d$ で $d\le24$ は各反復で二次時間の積を使う（$K\ge2$ で $O(d^2\log K)$）。$d>24$ では $O(d\log d\log K)$ 時間、作業領域 $O(d)$。
NTT 長は高々 $2^{23}$。末尾の零を除いた実効長により内部の変換長が決まり、上限を超える場合は `std::length_error`。
