---
title: 最大辺費用を最小化する割当
documentation_of: ../../daily/optimization/BottleneckAssignment.hpp
---

行から列へ割当可能な辺と費用が与えられる。全ての行を相異なる列へ割り当て、使う辺のうち最大の費用を最小にする。

## API

- `bottleneck_assignment(rows, cols, edges)`：辺は `BottleneckAssignmentEdge{row,column,cost}`。結果は `std::optional<BottleneckAssignmentResult>`。`maximum_cost` は選んだ辺の最大費用（任意の符号付き64ビット）、`edge[i]` は行 $i$ が使った元の入力辺の0始まり番号。
- 未登録の辺は使えない。平行辺と負の費用は可。割当不能なら結果全体が `std::nullopt`。行がない場合は割当ありで、内部の `maximum_cost` のみ `std::nullopt`、`edge` は空。費用の総和は最適化しない。

## 使用例

合計費用ではなく、最も高い辺の費用を下げる。ここでは対角以外の2辺を選ぶ。

~~~cpp
#include "daily/optimization/BottleneckAssignment.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const BottleneckAssignmentEdge edges[]{ {0,0,0}, {0,1,5}, {1,0,6}, {1,1,9}};
    const auto r = bottleneck_assignment(2, 2, edges);
    assert(r && r->maximum_cost == 6);
    assert(r->edge[0] == 1 && r->edge[1] == 2);
}
~~~

## 制約（適用条件）

- 頂点番号は0始まり。負の行・列数は `std::invalid_argument`、範囲外の端点は `std::out_of_range`。辺数は `INT_MAX` 以下、行数は `INT_MAX` 未満（上限違反は `std::length_error`）。
- 異なる辺費用を候補として二分探索し、各閾値で二部マッチングを解く。辺数 $E$、異なる費用数 $D$、行と列の総数 $V$ とする。費用列のソートは $E\ge2$ で $O(E\log E)$。許可辺の構築を含む各マッチング判定は $O((V+E)\sqrt V)$。判定は $D\ge2$ で $O(\log D)$ 回、候補が1つなら一度でよい。追加空間は $O(V+E)$。

検索例：割当で最も悪い費用を下げる、最小最大マッチング、bottleneck assignment.
