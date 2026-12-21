---
title: 多項式の平行移動
documentation_of: ../../daily/fps/TaylorShift.hpp
---

多項式 $f(x)$ と定数 $c$ に対して、$f(x+c)$ の係数を求める。

## API

- `eez::daily::taylor_shift<T>(f,c,zero,one,conv,inv)`：入力と同じ長さの係数列を低次から返す。
- `conv(a,b)` は係数列の積を返す。積の末尾の零は省略できる。
- 長さ $N\ge2$ の場合、係数環で $(N-1)!$ が可逆であること。`inv` はその逆元を返す関数。
  階乗が0なら `invalid_argument`。合成数法では非零でも可逆とは限らないので、法と階乗が互いに素であることを呼び出し側で確認する。
- 係数は可換環の元で、`zero` と `one` はその零元と単位元。空列・定数は畳み込みも逆元も呼ばず、そのまま返す。

## 計算量

階乗で重み付けし、1回の畳み込みで変換する。畳み込みの時間（係数列の読み書きを含む）を $M(N)$ として $O(M(N))$ 時間に逆元計算1回。畳み込みを除く追加領域は $O(N)$。$N\le1$ は定数時間・空間。

~~~cpp
#include "daily/fps/TaylorShift.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    namespace ntt = eez::daily::ntt998;
    ntt::mint f[]{1,2,3};
    auto g = eez::daily::taylor_shift<ntt::mint>(
        f,2,0,1,ntt::convolution,[](ntt::mint v){ return v.inv(); });
    assert(g[0].val() == 17 && g[1].val() == 14 && g[2].val() == 3);
}
~~~
