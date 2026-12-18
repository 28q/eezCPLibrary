---
title: 二元二次形式の Walsh 値と真理値個数
documentation_of: ../../daily/linear-algebra/BinaryQuadraticSpectrum.hpp
---

## 問題

\(\mathbb F_2\) 上の二次多項式と周波数マスクが与えられる。線形項を加えた式の 0・1 の個数、または対応する Walsh 値を求める。

## API

`BinaryQuadraticSpectrum(upper,linear,constant), walsh(frequency), counts(frequency)`

\(d\) 行を渡し、各行のビット \(j>i\) を二次項 \(x_ix_j\) の係数とする。\(d\le64\)。
`linear` は一次項、`constant` は定数項。幅を超えたビットや、各行の対角・下三角に立ったビットは `std::invalid_argument`。照会では $q(x)$ に $\langle\texttt{frequency},x\rangle$ を加え、範囲外の周波数ビットは `std::out_of_range`。
`walsh` は `BinaryQuadraticBias{sign,exponent}`。値は `sign==0` なら0、それ以外は $\texttt{sign}\cdot2^{\texttt{exponent}}$。`counts` は 0 と 1 の個数で、個数が \(2^{64}\) のときは `two_to_64=true`。結果の添字は真理値 $0,1$。$2^{64}$ の場合の `value` は0なので、フラグを先に見る。それ以外は `value` に個数を返す。

## 計算量

構築 \(O(d^2)\)、照会と領域 \(O(d)\)

## 使用例

~~~cpp
#include "daily/linear-algebra/BinaryQuadraticSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::uint64_t> q{2,0};
    const eez::daily::BinaryQuadraticSpectrum form(q);
    const auto h=form.counts();
    assert(h[0].value==3 && h[1].value==1);
}
~~~
