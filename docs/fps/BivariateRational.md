---
title: 2 変数有理母関数の巨大な行番号の係数抽出
documentation_of: ../../daily/fps/BivariateRational.hpp
---

## 問題

二変数の P(x,y)/Q(x,y) から x の次数が K の行だけを取り出し、y の次数 n 未満の係数をまとめて求める。K は 64 ビットの上限まで指定できる。

## API

名前空間は `eez::daily::fps998`、法 998244353。
`BivariatePolynomial` は `std::vector<Series>` で、p[i][j] が $x^i y^j$ の係数。
各行の長さは異なってよく、省略項は 0。正の精度では Q(0,0) が非零であること。

- `rational_slice(p,q,K,n)` は $[x^K]P/Q$ を y の次数 n 未満に打ち切った長さ n の列。
- `bivariate_coefficient(p,q,K,j)` は $[x^K y^j]P/Q$。内部では j+1 項を計算する。小さい方を y の次数にすると効率がよい。

## 計算量

x 方向の最大行数を d、L=dn とする。係数を y の多項式として扱い、x に対して Bostan–Mori を行う。
入力のコピー・読み取りを除いて $O(L\\log L\\log(K+2))$ 時間、$O(L)$ 追加領域。
y の行間隔は 2n−1。各積の全長は $2^{23}$ 以下である必要がある。たとえば $4dn\\le 2^{23}$ なら収まる。
両方の次数が巨大な場合には向かない。

## 使用例

~~~cpp
#include "daily/fps/BivariateRational.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    BivariatePolynomial p{ {1} },q{ {1,-1}, {-1} };
    assert(rational_slice(p,q,5,4)==Series({1,6,21,56}));
    assert(bivariate_coefficient(p,q,5,3)==56);
}
~~~
