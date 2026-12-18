---
title: 不等間隔節点の有限差分重み
documentation_of: ../../daily/math/FornbergStencil.hpp
---

## 問題

互いに異なる 1 次元の節点と評価点に対して、各階の微分を
節点での関数値の重み付き和として求める有限差分公式を作る。
節点を共有する複数の標本列に同じ重みを再利用できる。

## API

- `FornbergStencil<Field>(nodes,point,order)`:
  N 個の節点に対して、0 階から order 階までを前計算する。\\(0\le\mathrm{order}<N\\)。
  評価点は節点に一致しても、節点の範囲外でもよい。
- `weights(k)`: 元の節点順の k 階微分重み。範囲外なら std::out_of_range。
- `apply(samples,k)`: 節点上の標本値に k 階の重みを適用する。
  0 階は補間値。標本値の長さが異なると std::invalid_argument。

Field は節点差の除算を扱う厳密な体、または浮動小数点型を使う。
重複節点、空節点列、不正な階数、非有限な浮動小数点節点・評価点は std::invalid_argument。
浮動小数点の重みや計算する節点差が非有限なら std::overflow_error。

得られる重みは次数 \\(N-1\\) 以下の補間多項式の微分に一致する。
一般の関数に適用した場合は微分の近似。節点の配置による条件数や丸め誤差の保証はない。

## 計算量

最大階数を \\(D\\) として、前計算は \\(O(N^2(D+1))\\) 算術演算、保存領域 \\(O(N(D+1))\\)。
一つの階への適用は \\(O(N)\\)。
節点を一つずつ追加する [Fornberg の漸化式](https://doi.org/10.1090/S0025-5718-1988-0935077-0) を使う。

## 使用例

~~~cpp
#include "daily/math/FornbergStencil.hpp"
#include <cassert>
int main() {
    const std::vector<double> nodes{-1,0,1};
    const std::vector<double> samples{1,0,1}; // f(x)=x*x
    const eez::daily::FornbergStencil<double> f(nodes,0,2);
    assert(f.apply(samples,1)==0&&f.apply(samples,2)==2);
}
~~~
