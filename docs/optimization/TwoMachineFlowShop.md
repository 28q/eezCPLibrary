---
title: 2機械フローショップの最短完了時刻
documentation_of: ../../daily/optimization/TwoMachineFlowShop.hpp
---

各仕事が機械 $1$、機械 $2$ の順に処理される。全仕事を終える時刻が最小となる実施順を求める。

## API

- `two_machine_flow_shop(jobs)`：各仕事を `FlowShopJob{first, second}` で指定する。
- `makespan` は全仕事の完了時刻、`order` は仕事番号の実施順。`first_finish[i]`、`second_finish[i]` は元の仕事 $i$ の各機械での完了時刻。

## 制約（適用条件）

- 各機械は同時に一つだけ処理できる。同じ仕事の二つの工程は重ねない。開始時刻の制約と工程の中断はない。
- 処理時間は符号なし64ビット（$0$ 可）。最小完了時刻が表せなければ例外。
- $N$ を仕事数として、時間 $O(N\log(N+1))$、空間 $O(N)$。
