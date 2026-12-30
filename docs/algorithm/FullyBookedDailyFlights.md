---
title: 時刻別頂点流入量と容量付き辺の一日一遷移による全辺飽和判定
documentation_of: ../../daily/algorithm/FullyBookedDailyFlights.hpp
---

## 問題

日・空港別に新しい乗客と定期便の容量が与えられる。各人は一日高々一便、翌日以降は再搭乗可能。全便を満席にする可否と最初の不足を求める。

## API

`shortage(newcomers,flights)`。新規人数は日×空港の矩形。`Flight{day,from,to,seats}` の日・空港は 0 始まり。`nullopt` は全便を満席にできる。不足が複数なら日→空港の順。人数は非負。

## 計算量

日数 $D$、空港数 $N$、便数 $M$ として時間 $O(DN+M)$、空間 $O(D+N+M)$。

## なぜ正しいか

一日を始めた時点で使える人数は、前日からの在庫・前日の着便・当日の新規客の和で確定する。出発便の総容量がその数以下なら好きに振り分けられる。その日の着便を全出発処理後にだけ戻すので、一人が同日二便に乗ることはない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FullyBookedDailyFlights.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F=FullyBookedDailyFlights;
    assert(!F::shortage({{1,0},{0,0}},{{0,0,1,1},{1,1,0,1}}));
    assert(F::shortage({{1,0}},{{0,0,1,1},{0,1,0,1}})->airport==1);
}
~~~
{% endraw %}
