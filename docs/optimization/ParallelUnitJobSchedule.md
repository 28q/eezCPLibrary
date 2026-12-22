---
title: 同一の並列機械で締切内にできる単位長ジョブの最大数
documentation_of: ../../daily/optimization/ParallelUnitJobSchedule.hpp
---

開始可能時刻と締切を持つ単位長の仕事列に対して、同じ機械を複数台使い、締切内に完了できる仕事の最大数と各開始時刻を求める。

## API

- `parallel_unit_job_schedule(jobs,machines)`：各仕事は `ParallelUnitJob{release,deadline}`。時刻は `int64_t` の整数。開始時刻 $t$ が $release\leq t<deadline$ のとき、区間 $[t,t+1)$ に処理できる。
- 結果は元の仕事番号・機械番号・開始時刻の組 `{id,machine,start}`。番号は0始まり。時刻順に返し、同時刻では機械番号を0から振る。締切が同じ候補は元の仕事番号順。
- 空の処理可能区間は選ばない。逆転した区間は `std::invalid_argument`。機械数0では空の結果だが、仕事の区間は検査する。時刻は負も可。

## 使用例

締切が1の2件を時刻0に別々の機械で処理すると、3件目も時刻1に処理できる。

~~~cpp
#include "daily/optimization/ParallelUnitJobSchedule.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const ParallelUnitJob jobs[]{ {0,1}, {0,1}, {0,2}};
    const auto r = parallel_unit_job_schedule(jobs, 2);
    assert(r.size() == 3 && r[0].start == 0 && r[1].start == 0);
    assert(r[2].id == 2 && r[2].start == 1);
}
~~~

## 計算量

- 仕事数 $N$ で時間 $O(N\log N)$、空間 $O(N)$。候補のない時間区間は飛ばす。

検索例：単位時間の仕事を複数台に割り振り締切内の個数を最大化、parallel unit job scheduling.
