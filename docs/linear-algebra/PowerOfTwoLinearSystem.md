---
title: 2 の冪を法とする連立合同式
documentation_of: //daily/linear-algebra/PowerOfTwoLinearSystem.hpp
---

## 問題

行列 \(A\)、右辺 \(b\)、法 \(2^B\) が与えられる。\(Ax\equiv b\pmod{2^B}\) の解全体を、特解および独立な巡回成分で求める。

## API

`power_of_two_linear_solve(bits,cols,A,b)`

\(m\) 行 \(n\) 列。係数は 64 ビット符号なし整数とし、ビット数は 0〜64。
解なしなら `nullopt`。そうでなければ `particular` と `kernel` を返す。
各成分の係数 \(t_i\) は \(0\le t_i<2^{\text{order_log2}_i}\)。
特解に \(\sum_i t_i\,\text{direction}_i\) を足した式が、すべての解を重複なく表す。
指数 64 を普通の 64 ビットシフトで展開せず、必要なら広い型を使う。

## 計算量

時間 \(O(1+m+n+mn+n^2+\min(m,n)(mn+n^2))\)、領域 \(O(1+m+n+mn+n^2)\)

## 使用例

~~~cpp
#include "daily/linear-algebra/PowerOfTwoLinearSystem.hpp"
#include <cassert>
int main() {
    const auto s=eez::daily::power_of_two_linear_solve(3,1,{ {2} },{4});
    assert(s && s->particular[0]==2 && s->kernel[0].direction[0]==4);
}
~~~
