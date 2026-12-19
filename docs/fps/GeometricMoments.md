---
title: 等差数列の累乗和・指数重み付き多項式の区間和と差分逆演算
documentation_of: ../../daily/fps/GeometricMoments.hpp
---

## 問題

初項 a、公差 b の等差数列を各次数 k で累乗し、公比 r の重みを付けて足す。
項数 N が巨大でも、$\\sum_{i=0}^{N-1} r^i (a+bi)^k$ を k=0 から指定上限まで列挙する。

## API

係数は法 998244353。名前空間は `eez::daily::fps998`。count と区間の端点は非負の 64 ビット整数。0 の 0 乗は 1。

- `geometric_moments(count,degree,ratio=1,first=0,step=1)` は N=count、r=ratio、a=first、b=step とした累乗和を degree 次まで返す。count=0 ならすべて 0。公差 0、公比 0 や 1 にも対応する。
- `sum_translates(f,count,ratio=1,step=1)` は $\\sum_{i=0}^{N-1} r^i f(x+bi)$ を f と同じ長さの係数列で返す。
- `antidifference(f,step=1,ratio=1)` は $r g(x+b)-g(x)=f(x)$ を満たす多項式 g を返す。r=1 では g(0)=0 を選ぶ。r=1 かつ b=0 は例外。
- `GeometricPolynomialSum plan(f,ratio=1,first=0,step=1)` で前処理し、`plan.sum(l,r)` で半開区間の指数重み付き和を返す。重みの指数は区間の先頭でも l のまま。`prefix(n)` は `sum(0,n)`。

## 計算量

必要な係数数 D に対して、列挙・平行移動の和・差分逆演算・区間和の前処理は $O(D\\log D)$ 時間、$O(D)$ 追加領域。公比の累乗には指数のビット数に線形の時間が加わる。
区間照会は端点を R として $O(D+\\log(R+2))$ 時間、$O(1)$ 追加領域。D は $2^{22}-1$ 以下を推奨。

## 使用例

~~~cpp
#include "daily/fps/GeometricMoments.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    auto sums=geometric_moments(4,3);
    assert(sums==Series({4,6,14,36}));
    GeometricPolynomialSum plan({0,0,1},2);
    assert(plan.sum(1,4)==90);
    assert(sum_translates({0,0,1},3)==Series({5,6,3}));
}
~~~
