---
title: 閉店までに窓口を利用できる最少待ちの到着時刻
documentation_of: ../../daily/algorithm/BestArrivalBeforeWindowClose.hpp
---

## 問題

営業時間と一定の受付所要時間、他の客の到着時刻がある。同着では自分が後ろに並ぶとき、受付が閉店までに終わり待ち時間が最少となる到着時刻を求める。

## API

`best_arrival_before_window_close(open,close,service,arrivals)`。非負整数時刻にのみ到着可能。`arrivals` は昇順（同着可）、同着の既存客全員の後に入る。所要時間は正。

## 計算量

時間 $O(N)$、出力を除く空間 $O(1)$。

## なぜ正しいか

既存客の到着と次の到着直前の間では、自分の前にいる人数が変わらず、前の客の終了時刻も一定である。時刻 $x$ に来た待ちは $\max(0,f-x)$。この区間で最小となる最も早い時刻は $f$ を区間に収めた値なので、各区間一候補を調べればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BestArrivalBeforeWindowClose.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=best_arrival_before_window_close(5,13,3,{4,7});
    assert(z && z->wait==2 && z->arrival==3 && z->start==5);
}
~~~
{% endraw %}
