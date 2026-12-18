---
title: 重みの大きい順に列挙する区間スケジュール
documentation_of: ../../daily/optimization/KBestIntervalSchedules.hpp
---

重みつきの区間列に対して、互いに交わらない区間の選び方を、総重みの大きい順に最大 $K$ 通り求める。

## API

- `k_best_interval_schedules(intervals,k)`：各区間は `RankedScheduleInterval{start,end,weight}`。結果は総重み `weight` と実施順の元の区間番号 `indices`。
- 区間は非空半開区間。接点だけを共有してもよい。空の選択も候補に含め、入力番号の集合が違えば別に数える。同点の順序は問わない。

## 制約（適用条件）

- 時刻・重みは符号付き64ビット。探索中の総重みが範囲外なら例外。
- 区間数 $N$、出力される添字数の総和 $L$ として、時間 $O(N\log(N+1)+KN+L)$、出力以外の空間 $O((K+1)N)$。

検索例：重ならない区間の上位Kスケジュール、次善の区間選択、k-best weighted interval schedules.
