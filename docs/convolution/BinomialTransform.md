---
title: 二項変換と逆変換
documentation_of: ../../daily/convolution/BinomialTransform.hpp
---

係数列 $a$ に対して、$b_n=\sum_{i=0}^n\binom ni a_i$ の全項を求める。また、逆変換を求める。

## API

- `binomial_transform<T>(a,zero,one,conv,inv,inverse=false)`：入力と同じ長さで結果を返す。
- `inverse=true` なら項に $(-1)^{n-i}$ を掛けた逆変換。
- 可換環で $(N-1)!$ が可逆であること。`inv` は単元の逆元。`conv` は通常の積で、末尾の零は省略してよい。空列・1項はそのまま。

## 計算量

階乗で重み付けして1回畳み込む。$O(M(N)+N)$ 時間と逆元計算1回、畳み込みを除き $O(N)$ 領域。

~~~cpp
#include "daily/convolution/BinomialTransform.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    namespace ntt=eez::daily::ntt998;
    const std::vector<ntt::mint> a{1,2,3};
    auto b=eez::daily::binomial_transform<ntt::mint>(
        a,0,1,ntt::convolution,[](ntt::mint v){return v.inv();});
    assert(b[0].val()==1 && b[1].val()==3 && b[2].val()==8);
}
~~~
