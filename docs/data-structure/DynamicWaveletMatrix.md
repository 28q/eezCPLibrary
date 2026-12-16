---
title: 挿入・削除できる Wavelet Matrix
documentation_of: ../../fast/data-structure/DynamicWaveletMatrix.hpp
---

## API

名前空間は `eez` です。

`DynamicWaveletMatrix<T, LOG>` は非負整数を格納します。値は LOG ビットに収めます。
`insert(i,x)` は位置 i への挿入、`erase(i)` は削除、`set(i,x)` は上書きです。

`kth_smallest(l,r,k)` は半開区間 [l,r) の小さい順で 0 始まりの第 k 要素です。
例えば `[5,2,2,9]` なら `kth_smallest(0,4,1)` は 2 です。
`range_freq(l,r,a,b)` は同じ区間で a 以上 b 未満の要素数を返します。
値が負の場合は順序を保つようあらかじめ座標圧縮してください。

## 計算量

長さ N、ビット幅 W で構築 O(NW)。動的なビット列での順位照会は各層 O(log N)、
全体 O(W log N) 時間です。挿入・削除も W 層を更新します。
