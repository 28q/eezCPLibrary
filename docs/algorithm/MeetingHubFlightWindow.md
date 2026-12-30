---
title: 全頂点から同一頂点への往復時刻付き辺の共通滞在期間最小費用
documentation_of: ../../daily/algorithm/MeetingHubFlightWindow.hpp
---

## 問題

日付指定の発着便から各都市一人ずつを中央会場へ往復させる。全員が会場で指定の日数を丸ごと過ごせる最小運賃を求める。

## API

`minimum(cities,days,flights)`。各 `Flight{day,city,inbound,fare}` の `city` は0始まり、`inbound=true` は中央会場へ向かう便。到着日・出発日は滞在日数に数えない。

## 計算量

便数 \(M\)、都市数 \(N\) に対して時間 \(O(M\log M+N)\)、空間 \(O(M+N)\)。

## なぜ正しいか

往路の最終許容日以前と復路の最初の許容日以後で、それぞれ都市別最安を独立に選べる。往路の最安値が改善するのは新しい到着便の日だけなので、その日を列挙して復路の集計を二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MeetingHubFlightWindow.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=MeetingHubFlightWindow;
    assert(A::minimum(1,2,{{4,0,true,6},{7,0,false,5}})==11);
}
~~~
{% endraw %}
