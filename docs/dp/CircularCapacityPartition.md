---
title: 容量制約付きの円環列の最少区間分割
documentation_of: ../../daily/dp/CircularCapacityPartition.hpp
---

非負整数の円環列と容量に対して、指定位置から1周を切り開き、各区間の和が容量を超えない最少区間分割を求める。

## API

- `CircularCapacityPartition(a,capacity)`：入力は `std::span<const std::uint64_t>`。列を2周分とみなして全開始位置を前処理する。
- `minimum_parts(start)` は指定位置からちょうど1周の最少区間数、`lengths(start)` はその非空区間の長さの列（合計 $N$）。どちらも開始位置は $[0,N)$、範囲外なら空列でも `std::out_of_range`。実現不能なら `std::nullopt`。
- `best_start()` は全開始位置の中での最適な `(区間数,開始位置)`。区間数同値なら最小の開始位置。空列・実現不能では `std::nullopt`。

## 制約（適用条件）

- 列要素・容量は符号なし64ビット。全列の合計が64ビットに収まらない場合も処理できる。要素が容量を超える入力は開始位置によらず実現不能。容量0で要素がすべて0なら、非空列は1区間。空列には開始位置が存在しない。
- 列長 $N\ge2$ の実現可能な列で前処理・保持領域 $O(N\log N)$。しゃくとりで最長区間を求め、ダブリングで開始位置ごとの個数を $O(\log N)$ で返す。復元は出力長に比例し、`best_start()` は呼ぶたび全開始位置を調べるため $O(N\log N)$。実現不能な列は要素検査に高々 $O(N)$。

検索例：円環を容量以内の区間に切る、全始点の最少分割、circular partition minimum groups under capacity.
