---
title: 時刻付き辺の既存接続を保つ遅延伝播の最小値
documentation_of: ../../daily/algorithm/TimetableConnectionDelay.hpp
---

## 問題

各便に最低遅延があるとき、元の時刻表で可能だった全乗継を保つよう各便の遅延を成分別に最小化する。

## API

`timetable_connection_delay(n, trips)`。`DelayProtectedTrip{from,to,departure,arrival,min_delay}` の各時刻・最低遅延は `uint32_t`、出発 < 到着。元の到着時刻と発車時刻が同じ乗継を含む。各便の遅延は `vector<uint64_t>`。

## 計算量

$M$ 便、$N$ 駅に対して時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

便 $j$ の実発車の下限は元の発車に最低遅延を足したものと、元の時刻表上で接続可能だったすべての便の実到着の最大値である。元時刻のイベントを順に調べ、同時刻は到着を先に処理する。出発は到着より厳密に早いので、その時点の下限を達成する選択で後の制約を悪化させない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TimetableConnectionDelay.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto d=timetable_connection_delay(3,{{0,1,2,5,4},{1,2,6,8,0}});
    assert((d==std::vector<std::uint64_t>{4,3}));
}
~~~
{% endraw %}
