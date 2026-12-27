---
title: 商と余りが一致する正整数対を二つの上限の内側で数える
documentation_of: ../../daily/algorithm/EqualQuotientRemainderPairs.hpp
---

正整数 $a\le X$ と $b\le Y$ を独立に選び、$a$ を $b$ で割った商と余りが同じになることを要求する。 該当する順序付き対の個数を返す。

## API

`equal_quotient_remainder_pairs(x,y)`。各上限は64ビット非負、$X\le10^{12}$。範囲が空なら0。

~~~cpp
#include "daily/algorithm/EqualQuotientRemainderPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(equal_quotient_remainder_pairs(12,4)==5);
}
~~~

## 正当性と計算量

共通の商・余りを $q$ とすると $a=q(b+1)$ かつ $1\le q<b$。一つの $q$ につき $q+1\le b\le\min(Y,\lfloor X/q\rfloor-1)$ の個数を足す。この区間が空になると以降も空で、$q$ は平方根以下までしか現れない。

時間 $O(\min(Y,\sqrt X)+1)$、空間 $O(1)$。
