---
title: 整数除算の商が一定な区間
documentation_of: ../../daily/math/QuotientIntervals.hpp
---

非負整数 $N$ と正整数の区間 $[L,R]$ に対して、$\lfloor N/d\rfloor$ が一定となる $d$ の最大区間を列挙する。

## API

- `for_each_quotient_interval(n,l,r,visit,reverse=false)`：`visit` に `{first,last,quotient}` を渡す。区間の両端を含む。
- 通常は小さい分母から、`reverse=true` は大きい分母から列挙する。後者は商の昇順。
- $L>R$ は空。$L=0$ は例外。商が0の区間も含む。64ビット符号なし全域。

## 計算量

出力区間数を $K$ として $O(K)$ 時間、$O(1)$ 追加領域。$K=O(\sqrt{N}+1)$。

~~~cpp
#include "daily/math/QuotientIntervals.hpp"
#include <cassert>
int main() {
    unsigned k=0;
    eez::daily::for_each_quotient_interval(7,1,12,[&](auto block) {
        if (block.quotient==0) assert(block.first==8 && block.last==12);
        ++k;
    });
    assert(k==5);
}
~~~
