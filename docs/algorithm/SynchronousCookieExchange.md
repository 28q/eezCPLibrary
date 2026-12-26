---
title: 三人全員が偶数個の間、各人が他の二人に半分ずつ渡す交換回数を求める
documentation_of: ../../daily/algorithm/SynchronousCookieExchange.hpp
---

三人のクッキー個数が与えられる。全員の個数が偶数なら、各人は手元を半分ずつにして他の二人へ同時に渡す。 初めて一人以上が奇数個になるまでの回数、または永久に起きないことを返す。

## API

`synchronous_cookie_exchange(a)` は非負64ビット3個。永久なら `nullopt`。

~~~cpp
#include "daily/algorithm/SynchronousCookieExchange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(synchronous_cookie_exchange({4,12,20})==3); assert(!synchronous_cookie_exchange({8,8,8}));
}
~~~

## 正当性と計算量

全員が同じ偶数なら動かない。それ以外で操作を一回行うごとに、任意の二人の差は符号を反転し絶対値が半分になる。従って三人が異なるまま無限に続くことはない。各値を先に半分にしてから足せば64ビット上限でも安全。

初期の最大差を $D$ として時間 $O(\log(D+2))$、空間 $O(1)$。
