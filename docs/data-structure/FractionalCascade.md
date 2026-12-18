---
title: 複数の整列済み列で同じ値を二分探索
documentation_of: ../../daily/data-structure/FractionalCascade.hpp
---

同じ順序で整列済みの複数の列と、照会キーが与えられる。指定した連続範囲の列それぞれで、同じキーの下限・上限の位置を求める。

## API

- `FractionalCascade(catalogs,less)`：各列は同じ比較順で非減少とする。重複・空列可。
- `lower_bounds(l,r,key)`：列 $l,\ldots,r-1$ ごとに、比較順で `key` より前にない最初の添字。
- `upper_bounds(l,r,key)`：同じ列範囲で、`key` より後にある最初の添字。
- `catalogs()`：列数。見つからない列の値はその列の長さ。照会列範囲が空なら空配列。

## 計算量

列の総長 $N$、列数 $C$ として前計算・領域 $O(N+C)$。
$K$ 個の連続する列を照会する時間は $O(\log(N+1)+K)$。比較と値のコピーは各 $O(1)$ とする。
