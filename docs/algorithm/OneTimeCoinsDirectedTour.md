---
title: 再訪できる有向道路で一度限りの金貨を最大回収
documentation_of: ../../daily/algorithm/OneTimeCoinsDirectedTour.hpp
---

## 問題

有向道路網の各駅に一度だけ回収できる非負の金貨がある。任意の駅を何度でも通れるとき、一回の旅程で集められる最大金額を求める。

## API

`one_time_coins_directed_tour(coins, arcs)`。金額は非負の `uint32_t`。空入力は 0。

## 計算量

時間・空間ともに $O(N+M)$。

## なぜ正しいか

同じ強連結成分の中なら任意の入口・出口を結ぶ間に全地点を回収できる。成分を一度出ると二度と戻れず、旅程は縮約 DAG の一つの道になる。成分の全金額を重みとする最長路を求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneTimeCoinsDirectedTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(one_time_coins_directed_tour({1,8,3},{{0,1},{1,0},{1,2}})==12);
}
~~~
{% endraw %}
