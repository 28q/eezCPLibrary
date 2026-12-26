---
title: 料理の採用と調理順を選び日順で重み付けした満足度を最大にする
documentation_of: ../../daily/algorithm/WeightedCompletionDishes.hpp
---

各料理は一日かかり、採用しないこともできる。空き日なしで料理を順に作ると、$t$ 日目の寄与は $t$ とその料理の満足度の積になる。 最大の満足度総和と実現する料理の元添字順を求める。

## API

`weighted_completion_dishes(values)` は `score,order` を返す。満足度は符号付き32ビット、件数は32ビット以内。最大値が64ビットを超す場合は `overflow_error`。

~~~cpp
#include "daily/algorithm/WeightedCompletionDishes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{-1,-8,0,5,-9}; auto r=weighted_completion_dishes(a); assert(r.score==14 && r.order.size()==3);
}
~~~

## 正当性と計算量

使う件数を固定すると大きい満足度からその件数を採用すべきで、調理は小さい順が最適（隣接交換）。大きい順に候補を前に追加すると既存の調理が一日ずつ遅れるので、点数の増分は新しい接尾辞全体の満足度和。これが正でなくなった後は、それ以下の候補を足しても改善しない。

時間 $O(N\log N)$、空間 $O(N)$。
