---
title: Farey 数列の順位・選択と原始格子点の個数
documentation_of: ../../daily/math/FareyIndex.hpp
---

正整数 $N$ に対して、分母が $N$ 以下の既約分数を $[0,1]$ に限って並べた Farey 数列の個数・順位・指定順位の値を求める。同じ前処理から、正の整数座標の長方形内で互いに素な座標対の個数も求める。

## API

`eez::daily::FareyIndex(N, max_denominator=4'000'000)` で構築します。
入力の $N$ は1以上で、呼出側指定の予算、符号付き32ビットの最大値、内部ベクトルの長さ制限を満たすこと。予算は分母上限であり、Farey 数列長の上限ではない。
N=0 は `std::invalid_argument`、上限を超える場合は `std::length_error` です。

- `size()`：Farey 数列の長さ。0/1 と 1/1 をともに含みます。
- `count_leq(p,q)`：閾値 $p/q$ 以下の要素数（等しい分数も含む）。`p,q` は符号なし64ビットで、約分は不要。
  $q=0$ は `std::invalid_argument`。$q>0$ で $p=0$ なら $0/1$ の1要素、$p\ge q$ なら全要素。
- `kth(k)`：0-index の第 k 要素を既約分数 `{numerator, denominator}` で返します。
  k が範囲外なら `std::out_of_range` です。
- `primitive_rectangle(width,height)`：`1<=x<=width, 1<=y<=height` で
  `gcd(x,y)=1` の組を `__uint128_t` で数えます。
  幅・高さは符号なし64ビット。小さい方が0なら0、小さい方が $N$ を超える場合は `std::out_of_range`。大きい方は $N$ を超えてもよい。原点や座標軸は数えない。

```cpp
#include "daily/math/FareyIndex.hpp"
#include <cassert>

int main() {
    const eez::daily::FareyIndex index(5);
    assert(index.size() == 11);
    assert(index.count_leq(1, 2) == 6);
    const auto f = index.kth(1);
    assert(f.numerator == 1 && f.denominator == 5);
    assert(index.primitive_rectangle(3, 4) == 9);
}
```

## アルゴリズムと計算量

前処理は線形篩で Möbius 関数の累積和を作り、時間・メモリは O(N) です。
順位は Möbius 反転で共通因子を除き、`floor(N/d)` が同じ区間をまとめます。
各区間の床関数の和は Euclid 型の floor sum で厳密に計算します。
非自明な $0<p<q$ の順位照会は $O(\sqrt N\log q)$ 時間。両端の順位照会は定数時間。

選択では Stern–Brocot の隣接分数で目標を挟み、指数探索と二分探索で同方向への移動をまとめます。
移動回数の積は連分数の分母以下なので、順位照会の総回数は O(log N)、
時間は $N\ge2$ で $O(\sqrt N(\log N)^2)$。端点の選択は定数時間。
長方形は2つの商を同時にまとめるため、時間は `O(min(N, sqrt(width)+sqrt(height)))` です。
どちらも128ビット整数拡張を使い、浮動小数点は使いません。

検証は自作の正確な既約分数列と gcd の全探索です。
