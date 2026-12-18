---
title: 2 変数形式的冪級数の逆元
documentation_of: ../../daily/fps/BivariateSeriesInverse.hpp
---

## 問題

2 変数の形式的冪級数 \\(f(x,y)\\) の長方形係数表に対して、
\\(f(x,y)g(x,y)\equiv1\pmod{(x^N,y^M)}\\) を満たす \\(g\\) の同じ範囲の係数を求める。

## API

`bivariate_series_inverse<Field>(f,N,M,convolution)`:
入力と出力は row-major で、\\([x^iy^j]f\\) は f[i*M+j]。
空の長方形には空列を返し、要素数の不一致は std::invalid_argument。
サイズが表現できなければ std::length_error。

convolution は二つの係数 span を受け取り、通常の 1 変数多項式の積を返す。
係数には加減乗算と定数項の逆元が必要。厳密な体、または利用可能な
逆元演算を持つ可換環で \\(f(0,0)\\) が単元であること。非単元は std::domain_error。
畳み込み側の長さ制限も適用される。

## 計算量

長い辺を \\(H\\)、短い辺を \\(W\\) とする。1 変数の逆元で最初の行を作り、
長い辺方向の有効行数を毎段ほぼ倍増する。
各段で長さ \\(O(W\min(2^j,H))\\) の通常畳み込みを定数回行う。
たとえば NTT なら時間 \\(O(NM\log(NM))\\)。畳み込み側を除く作業領域は \\(O(NM)\\)。

\\(x^k\\) まで正しい逆元 \\(g\\) に対して、\\(g+g(1-fg)\\) の誤差は
\\((1-fg)^2\\) になる。補正の低い \\(k\\) 行はゼロなので、新しい行だけを追加できる。
\\(y\\) 指数の和が \\(2W-2\\) 以下なので、行の間隔を \\(2W-1\\) とするパックでは行をまたいで混ざらない。

[Library Checker: Inv of Bivariate Formal Power Series](https://judge.yosupo.jp/problem/inv_of_formal_power_series_2d) の公式生成ケースで確認した。

## 使用例

~~~cpp
#include "daily/fps/BivariateSeriesInverse.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<ntt998::mint> f{1,-1,-1,0};
    const auto g=bivariate_series_inverse<ntt998::mint>(f,2,2,ntt998::convolution);
    assert(g[0].val()==1&&g[1].val()==1&&g[2].val()==1&&g[3].val()==2);
}
~~~
