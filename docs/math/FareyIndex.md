---
title: Farey 数列の順位・選択と原始格子点の個数
documentation_of: //daily/math/FareyIndex.hpp
---

分母が N 以下の既約分数を [0,1] 内で昇順に並べた Farey 数列を、分数を列挙せずに照会します。
同じ Möbius 関数の表で、正の整数座標の長方形内にある互いに素な組も数えられます。

## API

`eez::daily::FareyIndex(N, max_denominator=4'000'000)` で構築します。
N は1以上で、予算と符号付き32ビット整数の上限以内である必要があります。
N=0 は `std::invalid_argument`、上限を超える場合は `std::length_error` です。

- `size()`：Farey 数列の長さ。0/1 と 1/1 をともに含みます。
- `count_leq(p,q)`：p/q 以下の要素数。p, q は `uint64_t` で、約分は不要です。
  q=0 は `std::invalid_argument`、p≥q なら全要素を数えます。
- `kth(k)`：0-index の第 k 要素を既約分数 `{numerator, denominator}` で返します。
  k が範囲外なら `std::out_of_range` です。
- `primitive_rectangle(width,height)`：`1<=x<=width, 1<=y<=height` で
  `gcd(x,y)=1` の組を `__uint128_t` で数えます。
  幅か高さが0なら0です。幅・高さの小さい方が N を超える場合は `std::out_of_range` です。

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
順位照会は O(√N·log(q+1)) 時間です。

選択では Stern–Brocot の隣接分数で目標を挟み、指数探索と二分探索で同方向への移動をまとめます。
移動回数の積は連分数の分母以下なので、順位照会の総回数は O(log(N+1))、
時間は O(√N·log²(N+1)) です。
長方形は2つの商を同時にまとめるため、時間は `O(min(N, sqrt(width)+sqrt(height)))` です。
どちらも128ビット整数拡張を使い、浮動小数点は使いません。

検証は自作の正確な既約分数列と gcd の全探索です。
