---
title: 体上の連立一次方程式・階数
documentation_of: ../../daily/linear-algebra/FieldLinearSystem.hpp
---

体上の行列 $A$ と右辺 $b$ に対して、$Ax=b$ が解をもつか判定する。
解があれば、特殊解 $x_0$ と零空間の基底を求める。

## API

- `field_rref(a, variables)`：先頭 `variables` 列をピボット候補にし、全列に行基本変形を適用する。
  省略時は全列が候補。結果の `matrix` は変形後、`pivots` はピボット列の昇順リストで、その長さが階数。
  係数部が正方形なら `determinant` に行列式が入る。
- `field_solve(a,b)`：矛盾は `std::nullopt`。それ以外は `particular` と `nullspace`。
  解全体は特殊解と零空間の和。
- `field_inverse(a)`：正方行列の逆行列。特異なら `std::nullopt`。

型は零・一・四則演算・正確な零判定を提供する体。素数法の `ModInt<P>` などを使う。
整数型や丸め誤差のある浮動小数点での使用は想定しない。

## 計算量

行数 $N$、係数列数 $M$、階数 $R$ で、拡大列なしの変形は $O(NM(R+1))$ 演算。
連立方程式では係数表・右辺・零空間の出力を含め、
時間 $O((N+1)(M+1)(R+1)+M(M-R))$、空間 $O(N(M+1)+M(M-R)+M)$。
$N$ 次正方行列の逆行列は $O(N^3)$ 演算・$O(N^2)$ 領域。

~~~cpp
#include <cassert>
#include "daily/linear-algebra/FieldLinearSystem.hpp"
#include "daily/math/ModInt.hpp"
int main() {
    using F = eez::daily::ModInt<17>;
    eez::daily::DenseMatrix<F> a(1,2);
    a(0,0) = a(0,1) = 1;
    auto s = eez::daily::field_solve(a, std::vector<F>{3});
    assert(s && s->particular[0] + s->particular[1] == 3);
    assert(s->nullspace.size() == 1);
}
~~~
