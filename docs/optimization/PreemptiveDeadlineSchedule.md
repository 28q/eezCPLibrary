---
title: 中断可能な仕事の最大遅れを最小化
documentation_of: ../../daily/optimization/PreemptiveDeadlineSchedule.hpp
---

開始可能時刻・処理時間・締切を持つ仕事列に対して、1台で中断と再開を許すとき、完了時刻から締切を引いた値の最大値を最小にする。

## API

- `preemptive_deadline_schedule(jobs)`：仕事は `PreemptiveDeadlineJob{release,duration,deadline}`。
- `max_lateness` は最大遅れ（負なら全仕事が締切より早く完了）、`completion[i]` は元の仕事 $i$ の完了時刻。`pieces` は時間順の実行片 `{job,start,end}`。
- 時間ゼロの仕事は開始可能時刻に完了する。仕事なしでは `max_lateness=nullopt`。

## 制約（適用条件）

- 時刻と処理時間は非負の符号付き64ビット。完了時刻はその範囲内。切り替えに費用や時間がかからない。
- 開始可能な仕事のうち締切最小のものを処理する。仕事数 $N$ に対して時間 $O(N\log(N+1))$、空間 $O(N)$。

検索例：リリース時刻のある中断可能スケジューリング、最大遅れ、preemptive earliest deadline first.
