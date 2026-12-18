---
title: 重み付き遅れ時間の最小化
documentation_of: ../../daily/optimization/WeightedTardiness.hpp
---

各仕事の処理時間、締切、重みが与えられる。1台で全仕事を処理するとき、締切を超えた時間と重みの積の総和を最小にする。

## API

- `weighted_tardiness(jobs)`：各仕事は `TardinessJob{duration,due,weight}`。結果の `cost` が最小費用、`order` が元の仕事番号の実施順。
- 時刻 $0$ から順番に、休止・中断なしで処理する。完了時刻を $C_i$ とすると、仕事の費用は $w_i\max(0,C_i-d_i)$。

## 制約（適用条件）

- 仕事数は $N\leq20$。値、全処理時間、最適費用は符号なし64ビット。最適でない順序の費用があふれる場合は無視する。
- 時間 $O(N2^N)$、追加領域 $O(2^N)$。各集合の最後に処理する仕事を選ぶ部分集合 DP。
