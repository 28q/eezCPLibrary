---
title: ディリクレ畳み込みと逆元
documentation_of: ../../daily/convolution/DirichletSeries.hpp
---

$1$ から $N$ までの数論的関数の値に対して、ディリクレ積またはディリクレ逆元の値を求める。

## API

- `dirichlet_product<T>(a,b,zero,add,mul)`：$c(k)=\sum_{d\mid k}a(d)b(k/d)$。両入力の長さは同じ。乗算は記載した順。
- `dirichlet_inverse<T>(a,zero,inv)`：$a*b=\delta$ を満たす $b$。$a(1)$ が両側単元であり、`inv` はその逆元を返すこと。
- 添字0は読み飛ばし、結果の添字0は `zero`。最大の添字までの値が得られる。

## 計算量

約数とその商の組を列挙する。積・逆元ともに $O(N\log(N+1))$ 時間、$O(N)$ 領域。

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
