---
title: 記録した旅程で案内が再計算された回数の最小・最大を求める
documentation_of: ../../daily/algorithm/NavigationRecalculationRange.hpp
---

## 問題

無向でなく有向の道路上の実際の移動列に対し、案内が常に目的地への最短路を選んだとき再計算が起きた回数の範囲を求める。

## API

`navigation_recalculation_range(n, arcs, path)`。都市列は非空で全て異なり、連続する二都市間に向きの合う辺が必要。道路本数での最短を案内し、次に指示した都市と実際の次都市が違うときだけ再計算する。戻り値は `(minimum,maximum)`。

## 計算量

$N$ 都市・$M$ 道路に対し時間・空間 $O(N+M)$。

## なぜ正しいか

逆 BFS で終点までの距離を求める。記録した一歩で距離がちょうど 1 減らなければ、どの最短案内もその一歩を指示できず必ず再計算する。距離が 1 減っても、そうなる別の隣接都市があれば異なる案内が可能。再計算のたびに以後の最短経路は選び直せ、再計算しない部分では記録の最短辺を続けて選べるので、下界も上界も同時に達成できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NavigationRecalculationRange.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((navigation_recalculation_range(4,{{0,1},{0,2},{1,3},{2,3}},{0,1,3})==std::pair<int,int>{0,1}));
}
~~~
{% endraw %}
