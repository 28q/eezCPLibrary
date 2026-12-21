---
title: 体上の連立一次方程式・階数
documentation_of: ../../daily/linear-algebra/FieldLinearSystem.hpp
---

体上の行列と右辺に対して、連立一次方程式に解があるか判定し、特解と零空間の基底を求める。 また、係数行列の階数・行列式・逆行列も求められる。

## API

名前空間は `eez::daily`。行列は `DenseMatrix<T>`。

- `field_rref(a,variables)`：先頭 `variables` 列をピボット候補にし、全列に行基本変形を適用する。
  省略時は全列が候補。結果の `matrix` は変形後、`pivots` はピボット列の昇順リストで、その長さが先頭の係数列だけからなるブロックの階数。
  係数部が正方形なら、その変形前の行列式を `determinant` に格納する。$0\times0$ の値は1。係数部が正方形でなければ `determinant` は `nullopt`。
- `field_solve(a,b)`：矛盾は `std::nullopt`。それ以外は `particular` と `nullspace`。
  `particular` は自由変数を0とした特解。全解は特解に零空間の基底の任意の線形結合を足したもの。
- `field_inverse(a)`：正方行列の逆行列。特異なら `nullopt`。行数と列数が異なる入力、右辺の長さが行数と異なる入力、`variables` が全列数を超える入力には、該当APIで `invalid_argument`。

型は零・一・四則演算・正確な零判定を提供する体。素数法の `ModInt<P>` などを使う。
整数型や丸め誤差のある浮動小数点での使用は想定しない。

## 計算量

行数 $N$、ピボット候補列数 $M$、候補列の階数 $R$、残りの列数 $C$ とすると、`field_rref` は $R>0$ で $O(N(M+C)R)$ 演算。階数0では候補列の走査と結果のコピーだけ。結果込みの要素領域は $O(N(M+C))$。
連立方程式では右辺を含む表の幅を $W=M+1$ とする。掃き出しでは $R$ 回の消去と初期走査があり、各処理は $O(NW)$。自由変数の基底出力には時間・領域とも $O(M(M-R))$ を使う。全体の領域は $O(NW+M(M-R))$。
$N>0$ 次の正方行列の逆行列は $O(N^3)$ 演算・$O(N^2)$ 領域。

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
