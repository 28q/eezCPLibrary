---
title: 同一の並列機械で締切内にできる単位長ジョブの最大数
documentation_of: ../../daily/optimization/ParallelUnitJobSchedule.hpp
---

開始可能時刻と締切を持つ単位長の仕事列に対して、同じ機械を複数台使い、締切内に完了できる仕事の最大数と各開始時刻を求める。

## API

- `parallel_unit_job_schedule(jobs,machines)`：各仕事は `ParallelUnitJob{release,deadline}`。開始時刻 $t$ が $release\leq t<deadline$ のとき、区間 $[t,t+1)$ に処理できる。
- 結果は元の仕事番号・機械番号・開始時刻の組 `{id,machine,start}`。0始まり。同時刻では異なる機械番号を用いる。
- 空の処理可能区間は選ばない。逆転した区間は不正。時刻は負も可。

## 計算量

- 仕事数 $N$ で時間 $O(N\log(N+1))$、空間 $O(N)$。候補のない時間区間は飛ばす。

検索例：単位時間の仕事を複数台に割り振り締切内の個数を最大化、parallel unit job scheduling.
