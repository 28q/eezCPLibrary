---
title: 挿入・削除できる Wavelet Matrix
documentation_of: ../../fast/data-structure/DynamicWaveletMatrix.hpp
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 非負整数列と、位置を指定する挿入・削除・上書きが与えられます。

### 求めるもの

- 照会ごとに、区間 [l,r) の k 番目に小さい値、または値が [a,b) に入る個数を求めます。

## 制約（適用条件）

- 区間は半開区間、順位 k は 0 始まりです。値は固定した W ビットに収めます。

## API

名前空間は `eez` です。

`DynamicWaveletMatrix<T, LOG>` は非負整数を格納します。値は LOG ビットに収めます。
- `insert(i,x)` / `erase(i)` / `set(i,x)`：位置 i へ挿入・削除・上書き。
- `kth_smallest(l,r,k)`：区間 `[l,r)` の 0 始まりで k 番目に小さい値。例：`[5,2,2,9]` で `kth_smallest(0,4,1)` は `2`。
- `range_freq(l,r,a,b)`：同じ区間で `a <= x < b` となる要素数。

負の値は、取り得る値を先に順序を保って座標圧縮してください。


## 計算量

- 長さを N、ビット幅を W とします。
- 構築: O(NW)。
- 更新・照会: O(W log N)。
