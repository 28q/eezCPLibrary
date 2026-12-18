---
title: 重み付き区間スケジューリング
documentation_of: ../../daily/optimization/WeightedIntervalScheduling.hpp
---

開始時刻・終了時刻・価値を持つ区間列に対して、互いに重ならない区間の合計価値の最大値と、その区間列を求める。

## API

- `weighted_interval_scheduling(intervals)`：各区間を `{start,end,value}` で指定する。
- 結果の `value` は最大価値、`indices` は選んだ元の区間番号を実施順に並べた列。空の選択も可能。
- 区間は半開区間 $[l,r)$。一つの終了時刻と次の開始時刻が一致してもよい。

## 制約（適用条件）

- 各区間は $l<r$。負の価値も指定できる。最適値が符号付き64ビットに収まらなければ `std::overflow_error`。
- $N\geq2$ で時間 $O(N\log N)$、空間 $O(N)$。
