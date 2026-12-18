---
title: 最大辺費用を最小化する割当
documentation_of: ../../daily/optimization/BottleneckAssignment.hpp
---

行から列へ割当可能な辺と費用が与えられる。全ての行を相異なる列へ割り当て、使う辺のうち最大の費用を最小にする。

## API

- `bottleneck_assignment(rows, cols, edges)`：辺は `BottleneckAssignmentEdge{row,column,cost}`。結果の `maximum_cost` と、行番号順の入力辺番号 `edge` を返す。
- 未登録の辺は使えない。平行辺と負の費用は可。割当不能は `nullopt`。行がない場合は空の割当で、最大費用は存在しない。

## 制約（適用条件）

- 頂点番号は $0$ 始まり。辺数は `INT_MAX` 以下、行数は `INT_MAX` 未満。
- 異なる辺費用を候補として二分探索し、各閾値で二部マッチングを解く。行と列の総数 $V$、辺数 $E$ として、時間 $O((V+E)\sqrt{V+1}\log(E+2))$、空間 $O(V+E)$。

検索例：割当で最も悪い費用を下げる、最小最大マッチング、bottleneck assignment.
