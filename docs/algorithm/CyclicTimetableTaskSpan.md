---
title: DAGの先行制約と周期時刻制約付き最小実行期間
documentation_of: ../../daily/algorithm/CyclicTimetableTaskSpan.hpp
---

## 問題

各作業の実行可能な周回時計の時刻と有向非巡回な先行関係に対し、全作業を行う最も短い時間幅を求める。

## API

`cyclic_timetable_task_span(period, phase, before)` は `{span, time}`。各時刻位相は $[0,P)$、同時刻で先行順に実行可能。空入力の幅は 0。閉路は不正。

## 計算量

始点数 $S$ として時間 $O(N+M+S\log S)$、空間 $O(N+M)$。

## なぜ正しいか

各辺の最短待ち時間は終点位相から始点位相を引いたものを周期で正規化した値。DAG の最長経路長で、各始点から必要な時間を得る。最初の作業を始点の位相から選び、各始点の初回時刻に最長経路長を足した最大を取る。位相を昇順に動かすと通過済みの始点だけが一周期遅れる。最良の開始時刻から DAG をもう一度順走すれば具体的な時刻が復元できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicTimetableTaskSpan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=cyclic_timetable_task_span(10,{8,2,4},{{0,1},{1,2}});
    assert(r.span==6 && r.time[1]==12);
}
~~~
{% endraw %}
