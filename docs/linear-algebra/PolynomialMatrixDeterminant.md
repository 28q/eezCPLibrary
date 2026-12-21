---
title: 多項式行列の行列式
documentation_of: ../../daily/linear-algebra/PolynomialMatrixDeterminant.hpp
---

各要素が多項式である正方行列 $A(x)$ に対して、$\det A(x)$ の係数列を求める。

## API

- `polynomial_matrix_determinant(a,zero,one,inv)`：外側から行・列・係数を並べた `vector<vector<vector<T>>>` を受け取り、体上で計算する。各要素、戻り値とも低次係数から並べる。
  行列が正方形でなければ `std::invalid_argument`。
- 零多項式は空列、空行列の行列式は1。入力係数列の末尾の零は許し、戻り値の末尾の零は取り除く。零多項式だけの行・列があれば補間せず空列を返す。
- 行ごと・列ごとの最大次数の和の小さい方を $D$ として、標数は0または $D$ より大きいこと。補間点 $0,1,\ldots,D$ が必要なので、実際の行列式の次数が小さいだけでは十分ではない。
  `inv` は検査済みの非零元の逆元そのものを返す。補間点が0に戻って重複すれば `std::invalid_argument`。

## 計算量

行列の次数を $N$、入力係数の総数を $S$、評価点数を $P=D+1$ とする。時間 $O(P(N^3+S)+P^2)$、入力を除く領域 $O(N^2+P)$。各点で行列式を求め、Newton 補間で係数へ戻す。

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
