---
title: 代表一人と残り全員の二つの強さ下限を満たす
documentation_of: ../../daily/algorithm/OneHeroReserve.hpp
---

代表一人の強さを $X$ 以上にし、残る全員の強さの合計を $Y$ 以上にする。訓練 1 回で誰か一人の強さを 1 上げられる。 各下限に対して最少の訓練回数を求める。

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
