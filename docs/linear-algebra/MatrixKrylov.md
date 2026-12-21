---
title: 線形写像のKrylov列とベクトル累乗
documentation_of: ../../daily/linear-algebra/MatrixKrylov.hpp
---

体上の線形写像 $A$ と初期ベクトル $v$ に対して、列 $v,Av,A^2v,\dots$ の最小の一次漸化式を求める。また、指定した指数 $k$ の $A^kv$ を求める。

## API

- `MatrixKrylov<T>(start,zero,one,apply,inv)`：`apply(span<const T>)` は $A$ を1回適用したベクトルを返す。結果の長さが初期ベクトルと異なれば `std::invalid_argument`。
  `inv` は非零ピボットの逆元そのものを返す。写像が線形であることや逆元の正しさを完全には検査しない。
- `recurrence()`：$A^dv=\sum_{i=0}^{d-1}c_iA^iv$ の係数列 $c$ の参照を返す。次数は別の返り値ではなく、列の長さ $d$。
- `power(k)`：$A^kv$。$k$ は符号なし64ビット。初期ベクトルが零なら `apply` は呼ばれず、係数列は空で各累乗結果は零ベクトル。$k<d$ では構築済みの項をコピーして返す。
- 核へのランダム射影を使わず、ベクトル全体を行消去する。体上の完全な線形演算が必要。

## 計算量

次元を $N$、列の最小次数を $d>0$ とする。構築は写像を $d$ 回適用し、そのほかに $O(Nd^2)$ 体演算。$k\ge2$ の照会は $O(d^2\log k+Nd)$、領域は $O(Nd)$。$k\le1$ の照会には $O(Nd)$、零ベクトルから始まる場合には構築・照会とも $O(N)$。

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
