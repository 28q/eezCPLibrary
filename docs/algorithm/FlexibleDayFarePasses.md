---
title: 連続でなくてよい日を束ねて回数券を使い、総運賃を最小化する
documentation_of: ../../daily/algorithm/FlexibleDayFarePasses.hpp
---

日ごとの運賃が与えられる。回数券一冊を定価で買うと任意の $D$ 日までの運賃を無料にできる。冊数制限はなく、残りの日は通常運賃を払う。 最小支払額、必要最少冊数、その冊数で無料にする日の元添字を返す。

## API

`flexible_day_fare_passes(fares,d,price)`。日運賃は非負32ビット、日数100万以下、$D>0$。節約額0なら買わず、最後の一冊は使い切らなくてよい。

~~~cpp
#include "daily/algorithm/FlexibleDayFarePasses.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,9,2,7}; auto p=flexible_day_fare_passes(a,2,10); assert(p.cost==13 && p.booklets==1);
}
~~~

## 正当性と計算量

冊数を固定すれば無料枠は運賃の高い日から埋めるのが最適。降順に $D$ 件ずつ区切ると一冊あたりの節約前運賃は単調非増加なので、合計が券価格を上回るグループでのみ購入する。

時間 $O(N\log N)$、空間 $O(N)$。
