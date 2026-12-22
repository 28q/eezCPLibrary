---
title: 2 の冪を法とする連立合同式
documentation_of: ../../daily/linear-algebra/PowerOfTwoLinearSystem.hpp
---

## 問題

ビット幅 $B$ と行列 $A$・右辺 $b$ に対して、$Ax\equiv b\pmod{2^B}$ の解全体を、特解と独立な巡回成分で求める。

## API

`eez::daily::power_of_two_linear_solve(bits,cols,A,b)`

- $m\times n$ の `A` と $m$ 個の `b` を `uint64_t` 要素で渡す。`cols` は $n$、`bits` は0～64。入力の上位ビットは法で切り落とす。次元の不一致や `bits>64` は `invalid_argument`。
- 解なしなら `nullopt`。解があれば長さ $n$ の `particular` と、`{direction,order_log2}` の列 `kernel` を返す。`direction` も長さ $n$。
各成分の係数 $t_i$ は $0\le t_i<2^{\text{order_log2}_i}$。
特解に $$\sum_i t_i\,\text{direction}_i$$ を足した式が、すべての解を重複なく表す。
式の各成分は法 $2^B$ の剰余として解釈する。$B=0$ なら法1で、全成分0の1解のみ。$B=64$ なら法は型で表せない $2^{64}$ だが、通常の `uint64_t` の折り返しで計算できる。
`order_log2=64` の係数は `uint64_t` の全域。$2^{64}$ を64ビットシフトで作らない。

## 計算量

行・列の可逆変形で得られる非零ピボット数を $R\le\min(m,n)$ とする。$B,m,n>0$ で時間 $O((R+1)(mn+n^2))$、結果を含む領域 $O(mn+n^2)$。
$m=0,B>0$ では $n$ 個の基底方向を返すため $O(n^2)$ 時間・領域。$B=0$ または $n=0$ なら行列の検査と特解の初期化のみで、時間の上界は $O(1+m+n+mn)$。

## 使用例

~~~cpp
#include "daily/linear-algebra/PowerOfTwoLinearSystem.hpp"
#include <cassert>
int main() {
    const auto s=eez::daily::power_of_two_linear_solve(3,1,{ {2} },{4});
    assert(s && s->particular[0]==2 && s->kernel[0].direction[0]==4);
}
~~~
