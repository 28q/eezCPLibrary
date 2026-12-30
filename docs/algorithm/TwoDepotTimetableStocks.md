---
title: 二頂点間の時刻付き移動と再使用可能時刻付き最少初期資源数
documentation_of: ../../daily/algorithm/TwoDepotTimetableStocks.hpp
---

## 問題

二駅間の運行表と到着後の整備時間が与えられる。全ての便を定刻に運行するため、各駅に最初に置くべき最少の編成数を求める。

## API

`minimum(trips, turnaround)` は車庫 0, 1 の最少初期編成数を返す。各便は `(出発車庫, 出発時刻, 到着時刻)`。到着後ちょうど整備が済んだ時刻の便には再利用できる。時刻と整備時間は `uint32_t`、便数は `int` 内。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

各車庫の需要は出発で一つ増え、反対側から到着して整備が終わると一つ減る。同時刻の整備完了を出発より先に処理する。需要累積の最大値より初期編成を減らすと、最大値を記録した時刻に不足する。最大値だけ置けば常に不足せず、どの在庫編成を使ってものちの運行は変わらない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoDepotTimetableStocks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using T=TwoDepotTimetableStocks; std::vector<T::Trip> trips{{0,5,9},{1,11,15}};
    auto a=T::minimum(trips,2); assert(a[0]==1 && a[1]==0);
}
~~~
{% endraw %}
