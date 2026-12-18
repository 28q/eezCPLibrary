---
title: ディリクレ畳み込みと逆元
documentation_of: ../../daily/convolution/DirichletSeries.hpp
---

$1$ から $N$ までの数論的関数の値に対して、ディリクレ積またはディリクレ逆元の値を求める。

## API

- `dirichlet_product<T>(a,b,zero,add,mul)`：$c(k)=\sum_{d\mid k}a(d)b(k/d)$。両入力の長さは同じ。異なる長さなら `std::invalid_argument`。`add` は零元が `zero` の加算、乗算は記載した順。
- `dirichlet_inverse<T>(a,zero,inv)`：$a*b=\delta$ を満たす $b$。$\delta(1)=1$、$\delta(k)=0$ ($k>1$)。乗法が非可換でもよいが、$a(1)$ に両側逆元が必要で、`inv` はその逆元を返す。
- 添字0は読み飛ばす。入力と同じ長さを返し、添字0があれば `zero`。長さ0の入力には空列を、長さ1には `{zero}` を返し、逆元は計算しない。

## 計算量

約数とその商の組を列挙する。$N\ge2$ では積・逆元ともに環演算 $O(N\log N)$、結果の領域 $O(N)$。逆元では $N\ge1$ のとき追加で逆元計算1回、作業領域は結果を除き $O(1)$。

~~~cpp
#include "daily/convolution/DirichletSeries.hpp"
#include <cassert>
#include <functional>
int main() {
    std::vector<int> ones(7,1);
    auto mu=eez::daily::dirichlet_inverse<int>(ones,0,[](int x){return x;});
    auto e=eez::daily::dirichlet_product<int>(ones,mu,0,std::plus<>{},std::multiplies<>{});
    assert(mu[6]==1 && mu[4]==0 && e[1]==1 && e[6]==0);
}
~~~
