---
title: 中断可能な仕事の最大遅れを最小化
documentation_of: ../../daily/optimization/PreemptiveDeadlineSchedule.hpp
---

開始可能時刻・処理時間・締切を持つ仕事列に対して、1台で全仕事を中断可能として処理し、最大遅れの最小値と実施計画を求める。

仕事 $i$ の遅れは、完了時刻 $C_i$ から締切 $d_i$ を引いた $C_i-d_i$ とする。締切を過ぎる計画も許し、締切は完了可能性の制約ではない。

## API

- `eez::daily::preemptive_deadline_schedule(jobs)`：`PreemptiveDeadlineJob{release,duration,deadline}` の列を渡す。
- `max_lateness` は最小化した最大遅れ。負なら全仕事が締切より前に完了する。仕事なしでは `nullopt`。
- `completion[i]` は元の0始まりの仕事 $i$ の完了時刻。`pieces` は実行片 `{job,start,end}` を時刻順に並べた列。各片は半開区間で、空き時間は含めない。
- 処理時間0の仕事は `release` 時点で完了し、実行片は作らない。開始可能時刻・処理時間・締切のいずれかが負なら `invalid_argument`、完了時刻が `int64_t` の上限を越えれば `overflow_error`。

## 計算量

切り替えに費用や時間がかからないものとする。開始可能な未完了の仕事のうち締切が最も早いものを実行する。
仕事数 $N>0$ で時間 $O(N\log(N+1))$、空間 $O(N)$。実行片の個数も $O(N)$。

~~~cpp
#include "daily/optimization/PreemptiveDeadlineSchedule.hpp"
#include <array>
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::array jobs{PreemptiveDeadlineJob{0, 8, 20}, PreemptiveDeadlineJob{1, 2, 3}};
    const auto schedule = preemptive_deadline_schedule(jobs);
    assert(schedule.max_lateness == 0 && schedule.pieces.size() == 3);
    assert(schedule.completion[0] == 10 && schedule.completion[1] == 3);
}
~~~
