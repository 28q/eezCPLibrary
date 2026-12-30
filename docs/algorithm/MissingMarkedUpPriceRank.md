---
title: 床線形写像 floor((D+T)i/D) の像に含まれない第 k 正整数
documentation_of: ../../daily/algorithm/MissingMarkedUpPriceRank.hpp
---

正の元値 $i$ に対し表示価格は $\lfloor(D+T)i/D\rfloor$ となる。 どの元値からも現れない正整数を小さい順に並べた第 $k$ 項を返す。

## API

`missing_marked_up_price_rank(d,t,k)`。すべて正、$D+T\le2^{32}-1$。答えが64ビットを超える場合のみoverflow_error。

~~~cpp
#include "daily/algorithm/MissingMarkedUpPriceRank.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(missing_marked_up_price_rank(100,10,1)==10);
}
~~~

## 正当性と計算量

幅 $D+T$ にちょうど $T$ 個の欠番がある。さらに $x$ 以下に現れる正価格の数は $\lceil D(x+1)/(D+T)\rceil-1$ なので、第 $k$ 欠番は $\lceil k(D+T)/T\rceil-1$。商と余りに分けて積の桁あふれを防ぐ。

時間・空間 $O(1)$。
