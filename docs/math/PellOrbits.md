---
title: Pell 方程式の単数と軌道
documentation_of: ../../daily/math/PellOrbits.hpp
---

## 問題

平方数でない正整数 $D$ と整数 $N$ に対して、$x^2-Dy^2=N$ の整数解を基本単数で移り合う軌道に分け、各軌道の代表元を求める。
二次整環 $\mathbb Z[\sqrt D]$ を扱い、半整数係数を含む整数環全体の単数は求めない。

## API

- `PellOrbits<Int>(D, period_budget=100000, unit_bits=65536)`：
  D は符号なし64ビット、正の非平方数です。$D=0$ や平方数なら `std::invalid_argument`。連分数で基本単数を求めます。
  周期や単数のビット長が予算を超えるか、どちらかの予算が0なら `std::length_error`。
  Int は十分な精度の符号付き整数型（例: `boost::multiprecision::cpp_int`）。
- `Pair{x,y}` は x+y√D。 `norm(a)`、`sign(a)`、`multiply(a,b)`、
  `conjugate(a)` が使えます。`positive_unit()` は最小の 1 より大きいノルム+1単数、
  `negative_unit()` はノルム−1で 1 より大きい最小単数（存在しなければ `nullopt`）。
- `representatives(N,trial_budget)`：基本単数 ε の整数乗で移り合う各軌道から、
  正の実埋め込みの代表を1つ返します。負の解は符号を反転して得られます。
  $N=0$ なら試行上限 $0$ でも $(0,0)$ のみ返す。$N\ne0$ なら候補の $y$ の範囲が試行上限を超える場合に `std::length_error`。
  代表なしの空配列と、試行上限超過は異なります。

非零の代表 $\alpha>0$ は $|N|\le\varepsilon\alpha^2<|N|\varepsilon^2$ に入るように選ぶ。
候補範囲内の整数 y を走査するため、N や基本単数が大きい場合にも高速とは限りません。
計算は整数平方根と符号比較だけで行い、浮動小数点は使いません。

## 計算量

√D の連分数の周期を P とすると構築は O(P) 段です。
`representatives` は候補の y が T 個なら O(T) 回の整数平方根と O(T) 回の四則演算・比較を行います。
各演算の費用は整数のビット長に依存します。

```cpp
#include <cassert>
#include <boost/multiprecision/cpp_int.hpp>
#include "daily/math/PellOrbits.hpp"
int main() {
    using Z=boost::multiprecision::cpp_int;
    const eez::daily::PellOrbits<Z> pell(2);
    assert(pell.positive_unit().x==3 && pell.negative_unit()->x==1);
    const auto roots=pell.representatives(-1,10);
    assert(roots.size()==1 && pell.norm(roots[0])==-1);
}
```
