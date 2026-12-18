---
title: 先行制約つきスケジュールの最大費用最小化
documentation_of: ../../daily/optimization/PrecedenceMaxCostSchedule.hpp
---

処理順の制約と、各仕事の完了時刻による費用が与えられる。1台で全仕事を処理するとき、各仕事の費用の最大値を最小にする。

## API

- `precedence_max_cost_schedule(duration, precedence, penalty)`：辺 `{a,b}` は $a$ を $b$ より先に処理する制約。`penalty(i,t)` は仕事 $i$ を時刻 $t$ に完了した費用。
- 結果の `order` が実施順、`completion[i]` が元の仕事 $i$ の完了時刻。`maximum_cost` は最大費用で、仕事がなければ `nullopt`。制約に閉路があれば結果自体が `nullopt`。

## 制約（適用条件）

- 処理は時刻 $0$ から中断なし。全処理時間は符号なし64ビット。費用は符号付き64ビットで、仕事ごとに完了時刻に対して単調非減少。
- 仕事数を $N$、制約数を $M$ とすると、費用計算が定数時間の場合、時間 $O(N^2+M)$、追加領域 $O(N+M)$。
- 後続が残っていない仕事から、その時刻での費用が最小のものを選び、末尾から確定する。
