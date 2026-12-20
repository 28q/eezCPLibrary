---
title: 多項式の連分数・三項漸化式・連続行列式
documentation_of: ../../daily/fps/ContinuedFraction.hpp
---

## 問題

多項式の有限連分数を分子・分母の組にまとめる。直交多項式の三項漸化式や三重対角行列の行列式にも使える。

## API

- 長さ N の多項式列 A と長さ N−1 の多項式列 B を渡す。
- `continued_fraction(A,B)` は $A_0+B_0/(A_1+B_1/(\cdots))$ の分子と分母を `Fraction` で返す。N は正。
  割り算を行わず約分もしない。途中の分母が 0 でも行列積として処理する。結果の分母が 0 の場合もある。
- `continuant(A,B)` は $P_0=1, P_1=A_0, P_{i+1}=A_i P_i+B_{i-1}P_{i-1}$ の $P_N$ を返す。
  両方空なら 1。三重対角行列では A に対角成分、B に上下の隣接成分の積の符号を反転したものを渡す。

## 計算量

項数と全係数数の和を L とすると $O(L\log(L+2)\log(N+2))$ 時間、$O(L)$ 領域。
各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/ContinuedFraction.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    std::vector<Series> a(3,Series{0,1}),b(2,Series{-1});
    auto [p,q]=continued_fraction(a,b);
    assert(p==Series({0,-2,0,1}));
    assert(q==Series({-1,0,1}));
}
~~~
