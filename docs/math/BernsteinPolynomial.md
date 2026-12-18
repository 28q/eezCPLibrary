---
title: Bernstein 基底の多項式・部分区間分割
documentation_of: ../../daily/math/BernsteinPolynomial.hpp
---

## 問題

1 変数多項式に対して Bernstein 基底と単項式基底を変換し、指定点で分割した二つの多項式や微分を求める。

## API

- `BernsteinPolynomial<Field>(b)`: $n=b.size()-1$ とし、低い添字順の非空ベクトルを値渡しする。空は `std::invalid_argument`。
  $\sum_{k=0}^n b_k\binom nk t^k(1-t)^{n-k}$ を表す。係数の末尾が0でも基底次数 $n$ は長さから決める。`coefficients()` は入力した基底の係数列への定数参照。
- `from_power(a)` / `to_power()`: 単項式基底と相互変換。長さは維持し係数は低次数から並べる。
  この二操作だけは型の `/` で $1,\dots,n$ を割れることが必要。`from_power` に空入力は渡せない。通常の整数除算では一般に変換できない。
- `evaluate(t)` / `split(t)` / `derivative()`: 評価、$p(tu),p(t+(1-t)u)$ のペア、変数の微分。
  分割した2つの多項式も元と同じ基底次数で、座標は新変数 $u$。評価・分割は $t$ を $[0,1]$ に制限しない。微分は元の変数についてで、定数なら係数1個の零多項式を返す。
- `coefficient_bounds()`: 係数の最小・最大。実数上の $t\in[0,1]$ では多項式の値を挟む。
  浮動小数点の丸め誤差を含めた厳密区間ではない。

## 計算量

係数数 $N=n+1$ に対して、各基底変換、評価、分割は $O(N^2)$。
微分・係数境界は $O(N)$、補助空間は $O(N)$。
分割には de Casteljau の補間三角形の両端を使い、単項式基底に戻す必要はない。
実区間では Bernstein 基底が非負で総和 1 なので、係数境界が値の境界になる。

## 使用例

~~~cpp
#include "daily/math/BernsteinPolynomial.hpp"
#include <cassert>
int main() {
    const eez::daily::BernsteinPolynomial<double> p({0,0,1});
    const auto [left,right]=p.split(0.5);
    assert(left.evaluate(1)==0.25&&right.evaluate(0)==0.25);
}
~~~
