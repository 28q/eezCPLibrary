---
title: 帯行列の行列式と連立一次方程式
documentation_of: //daily/linear-algebra/BandedLinearSystem.hpp
---

## 問題

上下の帯幅が小さい正方行列 \(A\) と、右辺 \(b\) が与えられる。行列式および一意な解 \(Ax=b\) を求める。

## API

`BandedLinearSystem<F>(rows,lower,upper), determinant(), solve(rhs)`

体の厳密な演算を想定する。
各行は対角から下側 `lower`、上側 `upper` の範囲を行列の端で切り詰め、左から並べる。
`solve(rhs)` は正則行列の解を返す。特異なら右辺に関係なく `nullopt`。
空行列の行列式は 1。下帯幅を \(L\)、上帯幅を \(U\)、\(W=L+U+1\) とする。

## 計算量

前処理 \(O(1+n(L+1)W\log(W+1))\)、領域 \(O(1+nW)\)、右辺ごと \(O(1+nW)\)

## 使用例

~~~cpp
#include "daily/linear-algebra/BandedLinearSystem.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    const eez::daily::BandedLinearSystem<F> s({ {0,1}, {1,0} },1,1);
    const std::vector<F> rhs{3,7};
    assert(s.determinant()==F(100) && (*s.solve(rhs))[0]==F(7));
}
~~~
