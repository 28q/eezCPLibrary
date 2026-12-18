---
title: 重み付き完了時刻の総和を最小にする順序
documentation_of: ../../daily/optimization/WeightedCompletionSchedule.hpp
---

各仕事の処理時間と重みが与えられる。全仕事を1台で処理するとき、完了時刻に重みを掛けた値の総和を最小にする。

## API

- `weighted_completion_schedule(jobs)`：各仕事は `WeightedCompletionJob{duration,weight}`。
- `cost` は最小値、`order` は実施順の元の仕事番号、`completion[i]` は元の仕事 $i$ の完了時刻。
- 時刻 $0$ から全仕事が開始可能。仕事の中断なし。処理時間・重みは非負。

## 制約（適用条件）

- 処理時間と重みは符号付き64ビット、完了時刻と最小値は符号なし64ビットに収まること。
- 処理時間と重みの比で順序を決め、浮動小数点は使わない。仕事数 $N$ と倍率上限 $C$ で時間 $O(N\log(N+1)\log(C+2))$、空間 $O(N)$。

検索例：重み付き平均完了時刻の最小化、Smith則、weighted sum of completion times.
