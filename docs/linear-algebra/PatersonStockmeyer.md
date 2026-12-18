---
title: Paterson–Stockmeyer 法による多項式評価
documentation_of: ../../daily/linear-algebra/PatersonStockmeyer.hpp
---

## 問題

行列など、積を一回求めるコストが高い代数の元 \\(X\\) に対して、
多項式 \\(\sum_i a_iX^i\\) を評価する。同じ \\(X\\) に対する複数の多項式で前計算を共用する。

## API

- `PatersonStockmeyer(base, one, max_terms, multiply, block=0)`:
  代数の元 X、乗法単位元、係数列長の上限、順序を保つ積を渡す。
  block=0 なら上限の平方根を切り上げた値を用いる。
  上限がゼロ、またはブロック幅が上限を超える場合は std::invalid_argument。
- `evaluate<Coef>(coefficients,zero,add_scaled)`:
  低次数から順に並べた係数列と加法単位元を受け取る。
  `add_scaled(acc,c,power)` は `acc` を更新し、左からの積 `c*power` を加える。コールバックには最後のブロックから渡し、同じブロック内では低次数から渡す。全体で次数の昇順にはならない。
  係数が空ならコールバックを呼ばず `zero`、上限を超えれば `std::length_error`。
- block_size() と capacity() は選んだブロック幅と係数数上限。

積の結合律・加法への分配律、および左からの作用について
\\((aX^i)X^j=aX^{i+j}\\) を仮定する。係数と X の可換性は不要。
係数との積も高価な場合、その分の積が削減されるわけではない。

## 計算量

ブロック幅 \\(B\\) で、前計算は、$B=1$ なら積0回、$B>1$ なら $B-2$ 回と、係数数上限が $B$ を超える場合の追加1回。保存は $O(B)$ 個の代数の元。
係数数 \\(N>0\\) の照会一回で、代数内の積は正確に \\(\lfloor(N-1)/B\rfloor\\) 回、
add_scaled は \\(N\\) 回。評価の追加領域は定数個の代数の元。

\\(1,X,\dots,X^{B-1}\\) を前計算し、ブロック内は安い係数との積で評価する。
ブロック同士は \\(X^B\\) を右から掛ける Horner 法でまとめる。

## 使用例

~~~cpp
#include "daily/linear-algebra/PatersonStockmeyer.hpp"
#include <cassert>
int main() {
    const std::vector<long long> p{1,2,3};
    eez::daily::PatersonStockmeyer plan(4LL,1LL,3,[](auto x,auto y){return x*y;});
    const auto value=plan.evaluate<long long>(p,0,[](auto& v,auto c,auto x){v+=c*x;});
    assert(value==57);
}
~~~
