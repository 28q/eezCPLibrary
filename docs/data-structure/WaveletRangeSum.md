---
title: キーと重みを分離した Wavelet Matrix 区間和
documentation_of: ../../daily/data-structure/WaveletRangeSum.hpp
---

キーと独立な重みを持つ列が与えられる。指定した添字区間とキー範囲を同時に満たす要素の重みの総和、またはキー順で先頭の $k$ 要素の重みの総和を求める。

## API

- `WaveletRangeSum(keys,weights,less)`：同じ長さのキー列・重み列から構築する。
- `box_sum(l,r,low,high)`：$i\in[l,r)$ かつ比較順でキーが $[low,high)$ にある重みを合計。
- `less_sum(l,r,high)`：$i\in[l,r)$ でキーが `high` より前の重みを合計。
- `smallest_sum(l,r,k)`：区間内で先頭 $k$ 個の重みを合計。比較上同じキーは元の位置順。
- `size()`：元の列長。空範囲と $k=0$ の合計は加法単位元。

負の重みを許す。重みの加減算と中間の累積和が型で表せること。
値の更新は扱わない。照会の事前登録は不要。

## 計算量

長さ $N$、異なるキー数 $M$ とすると構築 $O(N\log N)$、照会 $O(\log M)$、領域 $O(N\log M)$（各対数の最低値を $1$）。
