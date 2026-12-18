---
title: 線形写像のKrylov列とベクトル累乗
documentation_of: ../../daily/linear-algebra/MatrixKrylov.hpp
---

体上の線形写像 $A$ と初期ベクトル $v$ に対して、列 $v,Av,A^2v,\dots$ の最小の一次漸化式を求める。また、指定した指数 $k$ の $A^kv$ を求める。

## API

- `MatrixKrylov<T>(start,zero,one,apply,inv)`：`apply(span)` は $A$ を1回適用したベクトルを返す。
- `recurrence()`：最小の次数 $d$ と、$A^dv=\sum_{i=0}^{d-1}c_iA^iv$ の係数列 $c$ を返す。次数は列の長さ。
- `power(k)`：$A^kv$。$k$ は符号なし64ビット。`start=0` なら係数列は空で、結果は常に零ベクトル。
- 核へのランダム射影を使わず、ベクトル全体を行消去する。体上の完全な線形演算が必要。

## 計算量

次元を $N$、列の最小次数を $d$ として、構築は写像適用 $d$ 回と $O(N(1+d^2))$ 体演算。照会は $O(d^2\log(k+1)+Nd+N)$、領域は $O(N(1+d))$。

~~~cpp
#include "daily/linear-algebra/MatrixKrylov.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    const std::vector<F> start{1,0};
    eez::daily::MatrixKrylov<F> k(start,0,1,[](std::span<const F> x){
        return std::vector<F>{x[0]+x[1],x[0]};
    },[](F x){return x.inv();});
    assert(k.recurrence().size()==2 && k.power(9)[0]==F{55});
}
~~~
