---
title: 帯行列の行列式と連立一次方程式
documentation_of: ../../daily/linear-algebra/BandedLinearSystem.hpp
---

## 問題

上下の帯幅が小さい正方行列 \(A\) と、右辺 \(b\) が与えられる。行列式と、\(Ax=b\) の一意解を求める。

## API

`BandedLinearSystem<F>(rows,lower,upper), determinant(), solve(rhs)`

体の厳密な演算を想定する。
行列の次数 \(n\) は外側ベクトルの長さ。行 \(i\) は列 \([\max(0,i-L),\min(n,i+U+1))\) の値を昇順に並べる。帯の内側の零も省略しない。
`solve(rhs)` は分解を再利用して、正則行列の解を返す。右辺は長さ \(n\)。行・右辺の長さが不正なら `std::invalid_argument`、長さが正しく行列が特異なら右辺に関係なく `std::nullopt`。
空行列の行列式は1で、空の右辺には空の解を返す。下帯幅を \(L\)、上帯幅を \(U\)、\(W=L+U+1\) とする。

## 計算量

\(n>0\) で前処理 \(O(n(L+1)W\log(W+1))\)、領域および右辺ごとの時間 \(O(nW)\)。\(W+1\) は対角行列（\(W=1\)）の処理も含めるため。空行列は定数時間。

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
