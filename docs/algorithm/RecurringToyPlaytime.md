---
title: 休止時間の必要なおもちゃを間引き、一周順を繰り返せる時間を最大化する
documentation_of: ../../daily/algorithm/RecurringToyPlaytime.hpp
---

各おもちゃには一回の遊び時間 $E_i$ と、遊び終えてから再使用までの最短待ち時間 $R_i$ がある。いくつか捨て、残りを元順で一周ずつ繰り返す。次のおもちゃが間に合わなければ終了する。 可能なら無限に遊ぶ最少廃棄数、そうでなければ最長の遊び時間とその最少廃棄数を返す。

## API

`recurring_toy_playtime(toys)`。$1\le N\le10^6$、各遊び時間は正、待ち時間は非負の32ビット整数。結果の `duration==nullopt` は無限を表す。

~~~cpp
#include "daily/algorithm/RecurringToyPlaytime.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {5,10},{10,3} }; auto z=recurring_toy_playtime(a); assert(!z.duration && z.removed==0);
}
~~~

## 正当性と計算量

一周の時間を $S$ とすると、二周目で再使用できる条件は $E_i+R_i\le S$。二周目のどの接頭辞まで続けるかを順に伸ばし、通過させる必要があるのに条件違反のおもちゃを大きい $E_i+R_i$ から除く。違反は他を除いても解消しないので削除は強制。それ以外を残すと $S$ と通過済み時間がともに最大。各接頭辞で一周時間と通過済み時間を合わせて比較し、最後まで非空で通過できれば無限になる。

時間 $O(N\log N)$、空間 $O(N)$。
