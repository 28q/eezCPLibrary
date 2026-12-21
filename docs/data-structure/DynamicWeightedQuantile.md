---
title: 重み付き順位・中央値と絶対偏差の動的管理
documentation_of: ../../daily/data-structure/DynamicWeightedQuantile.hpp
---

整数座標とその重みへの変更が与えられる。
各照会時点で、重み付き順位で指定された座標や、絶対偏差の重み付き総和を求める。

## API

- `DynamicWeightedQuantile()`：空の状態に初期化する。
- `set_weight(x,w)`、`add_weight(x,w=1)`、`erase_weight(x,w=1)`：座標の重みを指定・加算・減算する。減算量が現在の重みを超える場合、変更せず `false`。重みが 0 になれば座標を取り除く。登録のない座標の重みは 0。
- `weight(x)`、`total_weight()`：指定座標の重みと総重み。
- `weight_below(x)`、`weight_at_most(x)`：座標が $x$ 未満・以下の重みの総和。
- `kth(k)`：各座標を重みの回数だけ並べたときの $0$ 始まりの $k$ 番目。範囲外は `nullopt`。
- `absolute_cost(x)`：$\sum_i w_i\lvert x-a_i\rvert$。
- `median_interval()`：上式を最小化する符号付き 64 ビット座標すべてを表す閉区間。総重み $T>0$ なら両端は順位 $\lfloor(T-1)/2\rfloor$ と $\lfloor T/2\rfloor$。
  総重みが $0$ の場合、全座標で費用は 0 だが代表区間としては `nullopt`。
- `minimum_cost()`：最小費用。総重みが $0$ の場合は $0$。

座標は符号付き 64 ビットで、事前登録不要。重みとその総和は符号なし 64 ビット。
総重みが `UINT64_MAX` を超える変更は、元の状態を保ったまま `std::overflow_error`。上限ちょうどの重みは有効。
費用は $hi\cdot 2^{64}+lo$ を表す符号なし 128 ビット相当の `Cost{hi,lo}`。二つの費用を直接比較でき、`decimal()` で十進文字列を取得可能。

[ABC127 F](https://atcoder.jp/contests/abc127/tasks/abc127_f) は、単位重みを加える場合に定数項を別管理して解ける。
このデータ構造では重みの一括変更・削除、中央値の最小・最大と任意点の費用も扱える。

## 計算量

座標のビット幅を $W$、正の重みを持つ座標数を $D$ とすると、各変更・照会は $O(1+\min(W,D))$、領域 $O(D)$。変更では前後の大きい方の $D$ を使う。
総重みの取得、空集合への中央値・費用照会、範囲外の順位指定はいずれも $O(1)$。
圧縮二分トライの各節点に重みと重み付き座標和を持たせる。
距離は高々 $2^{64}-1$ なので、費用は総重みとの積の上界 $\left(2^{64}-1\right)^2$ を超えない。
