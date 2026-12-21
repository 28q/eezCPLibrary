---
title: キーと重みを分離した Wavelet Matrix 区間和
documentation_of: ../../daily/data-structure/WaveletRangeSum.hpp
---

キーと独立な重みを持つ列が与えられる。指定した添字区間とキー範囲を同時に満たす要素の重みの総和、またはキー順で先頭の $k$ 要素の重みの総和を求める。

## API

- `WaveletRangeSum(keys,weights,less)`：同じ長さのキー列・重み列の `std::vector` から構築する。長さが異なれば `std::invalid_argument`。
- `box_sum(l,r,low,high)`：$i\in[l,r)$ かつ比較順でキーが $[low,high)$ にある重みを合計。
  キー端点自体が列に登録されている必要はありません。
- `less_sum(l,r,high)`：$i\in[l,r)$ でキーが `high` より前の重みを合計。
- `smallest_sum(l,r,k)`：添字区間内の要素をキーの比較順に並べた先頭 $k$ 個の重みを合計。
  重み自体で並べ替えるのではありません。比較上同じキーは元の位置順です。
- `size()`：元の列長。空範囲と $k=0$ の合計は加法単位元。

添字は $0\le l\le r\le N$、個数は $0\le k\le r-l$。添字・個数の範囲外、または比較順で逆転したキー境界は `std::out_of_range`。`box_sum` は空の添字区間でもキー境界を検査する。
比較は狭義弱順序で、照会時は `const` から呼び出せること。重みは `Weight{}` を単位元とする可換な加法を持ち、`+=` と減算を使う。負の重みも可。加減算と中間の累積和が型で表せることが必要。
値の更新は扱わない。照会の事前登録は不要。

## 計算量

長さ $N$、異なるキー数 $M$ とすると構築 $O(N\log N)$、照会 $O(\log(M+2))$、領域 $O(1+N(1+\log(M+1)))$。$N\le1$ の構築は定数時間。比較・重みの処理を定数時間とする。`smallest_sum(l,r,0)` は範囲を検査した後、定数時間。
