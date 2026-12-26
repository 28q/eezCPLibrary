---
title: 同所属の最後尾に続けて並ぶチーム待ち行列
documentation_of: ../../daily/algorithm/GroupedArrivalQueue.hpp
---

## 問題

入場者は、同じ所属の人がすでにいればその所属の最後の人の直後、いなければ待ち行列の末尾に加わる。入退場をオンラインで処理して次に退場する人を求める。

## API

`GroupedArrivalQueue(teams)` に `enter(team,person)` で入場、`leave()` で先頭の人の ID を返す。空なら `nullopt`。人 ID は任意の `int`、所属 ID は0始まり。空になった所属が再び入場したときは全体の末尾に付く。

## 計算量

所属数 $T$ の初期化は $O(T)$。各操作 $O(1)$、領域は在列者数 $N$ として $O(T+N)$。

## なぜ正しいか

同所属の人は常に1個の連続区間をなす。所属内部の FIFO と、現在参加している所属を区間順に並べた FIFO を別々に保てば、真ん中への挿入そのものは不要になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GroupedArrivalQueue.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    GroupedArrivalQueue q(2);q.enter(0,10);q.enter(1,20);q.enter(0,11);
    assert(q.leave()==10 && q.leave()==11 && q.leave()==20 && !q.leave());
}
~~~
{% endraw %}
