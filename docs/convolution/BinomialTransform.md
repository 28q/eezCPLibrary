---
title: 二項変換と逆変換
documentation_of: ../../daily/convolution/BinomialTransform.hpp
---

係数列 $a$ に対して、$b_n=\sum_{i=0}^n\binom ni a_i$ の全項を求める。また、逆変換を求める。

## API

- `binomial_transform<T>(a,zero,one,conv,inv,inverse=false)`：入力は `std::span<const T>`。結果は長さ $N=a.size()$ の `std::vector<T>`。
- `inverse=true` なら項に $(-1)^{n-i}$ を掛けた逆変換。
- `zero`, `one` は可換環の零元・単位元。$N\ge2$ では $(N-1)!$ が可逆であること。`inv` はこの階乗の逆元を返す。階乗が零なら実装は例外を投げるが、零でない非単元は検出しない。
- `conv` は低次から並べた係数列の通常の多項式積。末尾の零は省略できる。空列・1項では両コールバックを呼ばず、入力をコピーして返す。

## 計算量

$M(N)$ を長さ $N$ 同士の積の時間（係数列の読み書きを含む）とする。$N\ge2$ で $O(M(N))$ 時間（逆元計算1回は別）、畳み込みを除く領域 $O(N)$。$N\le1$ では定数時間。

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
