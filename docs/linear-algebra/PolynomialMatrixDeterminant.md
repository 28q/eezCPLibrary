---
title: 多項式行列の行列式
documentation_of: ../../daily/linear-algebra/PolynomialMatrixDeterminant.hpp
---

各要素が多項式である正方行列 $A(x)$ に対して、$\det A(x)$ の係数列を求める。

## API

- `polynomial_matrix_determinant(a,zero,one,inv)`：体上で計算する。各要素、戻り値とも低次係数から並べる。
- 零多項式は空列、空行列の行列式は1。入力係数列の末尾の零は許す。
- 行ごと・列ごとの最大次数の和の小さい方を $D$ として、体の標数は0または $D$ より大きいこと。`inv` は非零元を反転する。

## 計算量

行列サイズを $N$、入力係数の総数を $S$ とすると、時間は $O((D+1)(N^3+S)+D^2)$。入力を除く格納は $O(N^2+D)$。$D+1$ 点で行列式を評価し、Newton 補間で係数へ戻す。

~~~cpp
#include "daily/linear-algebra/PolynomialMatrixDeterminant.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    std::vector<std::vector<std::vector<F>>> a(2,std::vector<std::vector<F>>(2));
    a[0][0]={0,1};a[1][1]={1,1};
    a[0][1]={1};a[1][0]={2};
    const auto d=eez::daily::polynomial_matrix_determinant(a,F{0},F{1},[](F v){return v.inv();});
    assert(d.size()==3 && d[0]==F(-2) && d[1]==F(1) && d[2]==F(1));
}
~~~
