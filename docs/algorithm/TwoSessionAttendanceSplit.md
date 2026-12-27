---
title: 二つの日程を選び、参加可能日と前半の定員を守って全員を振り分ける
documentation_of: ../../daily/algorithm/TwoSessionAttendanceSplit.hpp
---

参加者ごとの日程別の出席可否が与えられる。異なる二日程を選び、第一の日にはちょうど $K$ 人、第二には残りの全員を割り当てる。 全員が出席できる二日程と各参加者の出席日を返す。無理なら解なし。

## API

`two_session_attendance_split(availability,days,k)`。各人の可否は0/1列。日数は最大1000。空参加者も許し、不正な表や定員は例外。

~~~cpp
#include "daily/algorithm/TwoSessionAttendanceSplit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint8_t>> a{ {1,0,0},{0,1,0},{1,1,1} }; auto z=two_session_attendance_split(a,3,2); assert(z && z->assigned.size()==3);
}
~~~

## 正当性と計算量

二日程を固定すると、片方しか出られない人の先は強制で、両方可能な人だけを自由に配れる。どちらにも出られない人がなく、強制先ごとの人数がそれぞれの定員以下であれば、この条件だけで十分。全ての順序付き日程組を調べる。

参加者 $N$、日程 $D$ として時間 $O(D^2(N+1))$、出力込み空間 $O(N)$。
