---
title: 三重対角行列の線形方程式
documentation_of: ../../daily/linear-algebra/TridiagonalSystem.hpp
---

三重対角行列 $A$ に対して、行列式と、指定した各右辺 $b$ に対する $Ax=b$ の一意解を求める。

## API

- `TridiagonalSystem<T>(lower,diag,upper,zero,one,inv)`：体上の三重対角行列を分解する。対角の長さが $N$、上下は $\max(N-1,0)$。
- `size()`、`singular()`、`determinant()`：サイズ・特異判定・行列式。空行列の行列式は1。
- `solve(b)`：同じ分解を再利用する。特異な場合は、解の存在にかかわらず `std::nullopt`。
- 零のピボットには必要な隣接行交換を行う。丸め誤差を考慮した数値解法ではない。

## 計算量

構築と各解の計算は $O(N)$ 体演算。格納領域は $O(N)$。

~~~cpp
#include "daily/linear-algebra/TridiagonalSystem.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<101>;
    const eez::daily::TridiagonalSystem<F> f({2},{0,3},{1},0,1,[](F x){return x.inv();});
    assert(f.determinant()==F(-2));
    const auto x=f.solve({5,23});
    assert(x && (*x)[0]==F(4) && (*x)[1]==F(5));
}
~~~
