---
title: 容量制約付きの円環列の最少区間分割
documentation_of: ../../daily/dp/CircularCapacityPartition.hpp
---

非負整数の円環列と容量に対して、指定位置から1周を切り開き、各区間の和が容量を超えない最少区間分割を求める。

## API

- `CircularCapacityPartition(a,capacity)`：すべての開始位置を照会できるように前処理する。
- `minimum_parts(start)` は指定位置からの最少区間数、`lengths(start)` は分割された区間の長さ列。
- `best_start()` は全開始位置の中での最適な `(区間数,開始位置)`。区間数同値なら最小の開始位置。実現不能なら `nullopt`。空列の全開始位置照会も `nullopt`。

## 制約（適用条件）

- 列要素・容量は符号なし64ビット。全列の合計が64ビットに収まらない場合も処理できる。要素が容量を超える入力は実現不能。
- 列長 $N$ で前処理・空間 $O(N\log(N+1))$。開始位置ごとの個数は $O(\log(N+1))$、復元は出力長に比例。最適開始位置の照会は $O(N\log(N+1))$。

検索例：円環を容量以内の区間に切る、全始点の最少分割、circular partition minimum groups under capacity.
