---
title: 選んだ一要素と残りの総和に下限を課す最小加算回数
documentation_of: ../../daily/algorithm/OneHeroReserve.hpp
---

一要素を $X$ 以上にし、残りの総和を $Y$ 以上にする。一操作で任意の要素を 1 増やせる。 各組の下限値 $(X,Y)$ に対する最少加算回数を求める。

## API

`HeroReserveIndex index(strength)` で非負32ビットの強さを前処理し、`index.minimum_training(x,y)` で64ビット費用を返す。人がいない、または一人だけで残り全員への正の要求がある場合は `nullopt`。

~~~cpp
#include "daily/algorithm/OneHeroReserve.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,7,10};
    HeroReserveIndex index(a);
    assert(index.minimum_training(8,12)==1);
}
~~~

## 正当性と計算量

全員の強さの和 $S$、代表の強さ $v$ とすると費用は $\max(0,X-v)+\max(0,Y-(S-v))$。$v<X$ では非増加、$v\ge X$ では非減少。従って整列済みの $X$ の直前と直後だけ比較すればよい。

人数 $N$、前処理時間 $O(N\log N)$、問い合わせ $O(\log N)$、空間 $O(N)$。
