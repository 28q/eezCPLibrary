---
title: 整数除算の商が一定な区間
documentation_of: ../../daily/math/QuotientIntervals.hpp
---

非負整数 $N$ と正整数の区間 $[L,R]$ に対して、$\lfloor N/d\rfloor$ が一定となる $d$ の最大区間を列挙する。

## API

- `for_each_quotient_interval(n,l,r,visit,reverse=false)`：`visit` に `QuotientInterval{first,last,quotient}` を1区間ずつ渡し、結果配列は作らない。両端を含み、区間を与えた $[L,R]$ で切り詰める。コールバックの戻り値は使わない。
- 通常は小さい分母から、`reverse=true` は大きい分母から列挙する。後者は商の昇順。
- $L=0$ は `std::invalid_argument`。$L>R$ かつ $L>0$ では何も呼ばない。商が0の区間も含む。`n,l,r` は `std::uint64_t`。

## 計算量

出力区間数 $K$ に対し、列挙の処理は $O(K)$ 時間（各コールバックの費用は別）、$O(1)$ 追加領域。非空区間で $N\ge1$ なら $K=O(\sqrt N)$、$N=0$ なら商0の1区間。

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
