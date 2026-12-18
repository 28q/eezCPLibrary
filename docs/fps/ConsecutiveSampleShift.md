---
title: 多項式の連続サンプルの移動
documentation_of: ../../daily/fps/ConsecutiveSampleShift.hpp
---

次数が $N$ 未満である多項式の値 $f(0),\dots,f(N-1)$ と $c$ に対して、$f(c),\dots,f(c+M-1)$ を求める。

## API

- `consecutive_sample_shift<T>(values,c,m,zero,one,conv,inv)`：指定した位置の値を順に返す。
- 体上で入力点 $0,\dots,N-1$ が相異なること。`conv` は通常の畳み込み、`inv` は非零の逆元。
- 出力点と入力点が一致すれば元の値を返す。有限標数で出力点が巡回してもよい。
- 入力が空なら零多項式として扱う。

## 計算量

$M_{\mathrm{conv}}(K)$ を長さ $O(K)$ の畳み込み時間として、$O(M_{\mathrm{conv}}(N+M)+N+M)$ 時間と逆元計算2回。畳み込みを除き $O(N+M)$ 領域。

~~~cpp
#include "daily/fps/ConsecutiveSampleShift.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    namespace ntt=eez::daily::ntt998;
    std::vector<ntt::mint> s{0,1,4};
    auto r=eez::daily::consecutive_sample_shift<ntt::mint>(
        s,3,3,0,1,ntt::convolution,[](ntt::mint x){return x.inv();});
    assert(r[0].val()==9 && r[1].val()==16 && r[2].val()==25);
}
~~~
