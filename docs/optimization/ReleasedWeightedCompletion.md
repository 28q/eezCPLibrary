---
title: 開始可能時刻付きの重み付き完了時刻最小化
documentation_of: ../../daily/optimization/ReleasedWeightedCompletion.hpp
---

開始可能時刻・処理時間・重みを持つ仕事を1台で中断せずに実行する。重み付き完了時刻の総和を最小にする順序を求める。

## API

- `released_weighted_completion(jobs)`：各仕事は `ReleasedCompletionJob{release,duration,weight}` で指定する。
- `cost` は最小値、`order` は実施順の元の仕事番号、`completion[i]` は元の仕事 $i$ の完了時刻。決まった順序の仕事は開始可能になり次第行うが、最適解では後から解禁される仕事を待つ場合もある。

## 制約（適用条件）

- $N\leq14$。全時刻と重みは符号なし64ビット。最大解禁時刻と処理時間総和の和、および最小目的値が範囲内であること。
- 処理済み集合ごとに完了時刻と費用の非劣状態を保持する。試した遷移数 $T$ で時間 $O(2^N+T\log(T+2))$、空間 $O(2^N+T)$。最悪では順列数規模になる。

検索例：リリース時刻付き単一機械の重み付き完了時刻、順列DP、released single machine weighted completion time.
