---
title: 二次無理数の床関数モーメント
documentation_of: ../../daily/math/QuadraticSurdFloorMoments.hpp
---

## 問題

同じ非負整数 $D$ を使う数 $(a+b\sqrt D)/c$ が与えられる。その床、またはその形の係数 $\alpha,\beta$ で定めた列 $y_i=\lfloor\alpha i+\beta\rfloor$（$0\le i<n$）の一次・二次モーメントを厳密に求める。

## API

- `QuadraticSurdFloorMoments<Int>(D)`：D を固定します。負の $D$ は `std::invalid_argument`。
  `Int` は符号付きの厳密整数型で、乗除・剰余・比較・シフトと
  64ビット整数との変換が必要です。中間値も収まる型を選んでください。
  型の既定値はありません。`boost::multiprecision::cpp_int` を利用できます。
- `Surd{a,b,c}` は `(a+b√D)/c`。分母 c は正に限り、0や負値は `std::invalid_argument`。
  分子の係数は負でも構いません。
- `floor(x)`：負の無限大方向へ丸めた整数。浮動小数点は使いません。
- `moments(n,alpha,beta)`：n は符号なし64ビット。結果は
  `sum`=Σy_i、`index_weighted`=Σi y_i、
  `binomial`=Σy_i(y_i−1)/2、`squares`=Σy_i²。
  $n=0$ なら全成分が0。ただし $\alpha,\beta$ の分母は空の列でも検査する。剰余ではなく厳密値を返す。

D が完全平方数なら有理数に直します。そうでなければ整数平方根で大小を扱います。
床列の整数部分を分離し、各等高線に最初に達する添字の床列へ変換します。
非終端の二段ごとに列長が半分以下になるため、再帰段数は O(log n)。
各段に多倍長の四則演算・最大公約数・整数平方根が必要で、
ビット計算量は中間整数のサイズに依存します。

```cpp
#include <cassert>
#include <boost/multiprecision/cpp_int.hpp>
#include "daily/math/QuadraticSurdFloorMoments.hpp"

int main() {
    using Z = boost::multiprecision::cpp_int;
    const eez::daily::QuadraticSurdFloorMoments<Z> plan(2);
    const auto r = plan.moments(5, {0,1,1}, {0,0,1}); // 0, 1, 2, 4, 5
    assert(r.sum == 12 && r.index_weighted == 37);
    assert(r.binomial == 17 && r.squares == 46);
    assert(plan.floor({0,-1,1}) == -2);
}
```
