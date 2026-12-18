---
title: 等比数列上の多点評価と多項式補間
documentation_of: ../../daily/fps/GeometricPolynomial.hpp
---

## 問題

多項式と等比数列 $a,ar,ar^2,\ldots$ に対して各点の値を求める。逆に、各点での値に対して多項式の係数を復元する。
係数は定数項から始まる昇順です。一般の多点評価と異なり、点列の等比性を使って畳み込みだけに帰着します。

## API

`eez::daily` 名前空間にあります。係数は可換環の要素で、`+`、`-`、`*`、等値比較が必要です。
`zero`、`one` は加法・乗法の単位元です。
`convolve(a,b)` は2つの係数 span の積を、末尾のゼロを含めて
`a.size()+b.size()-1` 個返してください。 `inverse(x)` は逆元を
`std::optional<T>` で返し、単元でなければ `std::nullopt` を返します。

- `geometric_evaluate<T>(coefficients, a, r, count, zero, one, convolve, inverse)`：
  点の順に count 個の評価値を返します。空の係数列はゼロ多項式です。
  r は原則として単元ですが、r=0・r=1・a=0・評価点が高々1個・定数多項式の場合は逆元不要です。
  r=0 では、最初は `a`、それ以降は0で評価します。評価では点の重複は問題ありません。
- `geometric_interpolate<T>(values, a, r, zero, one, convolve, inverse)`：
  n 個の評価値から次数 n 未満の多項式を復元し、n 個の係数を返します。
  n≥2 では a が単元であり、通常は r と全ての `1-r^j`（`1 <= j < n`）も単元である必要があります。
  例外として r=0、n=2 は有効です。n=0,1 では逆元は不要です。
  どちらの関数も、逆元のコールバックが必要な値に `nullopt` を返すか、畳み込みの戻り長が違えば `std::invalid_argument`。
  畳み込みサイズの計算が表現範囲を超えると `std::length_error`。

```cpp
#include "daily/convolution/ntt998.hpp"
#include "daily/fps/GeometricPolynomial.hpp"
#include <cassert>
#include <optional>
#include <vector>

int main() {
    using namespace eez::daily;
    using ntt998::mint;
    const auto inverse = [](mint x) -> std::optional<mint> {
        if (x == 0) return std::nullopt;
        return x.inv();
    };
    const std::vector<mint> f{1, 2, 3};
    const auto y = geometric_evaluate<mint>(f, 1, 2, 3, 0, 1, ntt998::convolution, inverse);
    assert((y == std::vector<mint>{6, 17, 57}));
    assert(geometric_interpolate<mint>(y, 1, 2, 0, 1, ntt998::convolution, inverse) == f);
}
```

## 計算量

畳み込みのコストを M とすると、係数 n 個を m 点で評価する時間は O(M(n+m))、
n 点からの補間は O(M(n)) です。畳み込みの作業領域を除くメモリはそれぞれ O(n+m)、O(n) です。
通常の評価では長さ `2n+m-2` の畳み込み出力を1回、補間では `3n-2` と `2n-1` を1回ずつ作ります。
例えば `daily/convolution/ntt998.hpp` を使う場合は、自前の最大出力長（2の23乗）以内に収めてください。

評価は三角数 T の恒等式 `T(i+j)-T(i)-T(j)=i*j` を用います。
補間では根の積と各点での導関数から重みを求め、評価と畳み込みで係数へ戻します。
逆元が必要なのは `D[n-1] = product(1-r^j, 1<=j<n)` までです。
r の位数が n で `1-r^n=0` でも補間できます。

検証：[等比多点評価](https://judge.yosupo.jp/problem/multipoint_evaluation_on_geometric_sequence)、
[等比多項式補間](https://judge.yosupo.jp/problem/polynomial_interpolation_on_geometric_sequence)。
