---
title: 有理母関数の指定係数
documentation_of: ../../daily/fps/RationalFunctionCoefficient.hpp
---

多項式 $P,Q$ と非負整数 $k$ に対して、形式的冪級数 $P(x)/Q(x)$ の係数 $[x^k]$ を求める。

## API

- `rational_function_coefficient(p,q,k,zero,conv,inv)`：係数は低次順の `std::vector<T>`。分子・分母を値渡しで受け取り、末尾の零を切る。可換環上で $Q(0)$ が単元であること。空の分母や定数項0は `std::invalid_argument`。零でない非単元の検出は逆元コールバックの責任。
- `conv(a,b)` は通常の積。末尾の零はなくてもよい。`inv` は単元の逆元を返す。
- 分子は空でも、次数が分母以上でもよい。空または計算中に零となる分子では `zero` を返し、逆元コールバックは呼ばない。`k` は符号なし64ビット整数。

## 計算量

$D$ を係数列の最大長、$M(D)$ を畳み込み時間（係数列の読み書きを含む）として $k\ge2$ で $O(M(D)\log k)$（最後の逆元計算を除く）。$k=0$ は末尾零除去などに $O(D)$、$k=1$ では畳み込みを高々2回行う。追加領域は畳み込みを除いて $O(D)$。$Q(-x)$ を掛けて偶数項か奇数項を残す操作を繰り返す。

~~~cpp
#include "daily/fps/RationalFunctionCoefficient.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    namespace ntt=eez::daily::ntt998;
    const std::vector<ntt::mint> p{0,1},q{1,-1,-1};
    auto f=eez::daily::rational_function_coefficient(
        p,q,10,ntt::mint{0},ntt::convolution,[](ntt::mint v){return v.inv();});
    assert(f.val()==55);
}
~~~
