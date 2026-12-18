---
title: 費用の小さい順に列挙する長方形割当
documentation_of: ../../daily/optimization/KBestAssignments.hpp
---

行から列への割当費用に対して、全行に相異なる列を割り当てる方法を、費用総和の小さい順に最大 $K$ 通り求める。

## API

- `k_best_assignments(cost,k)`：行列の各要素は `optional<int64_t>`。値のない辺は使えない。
- 結果は手法ごとの `cost` と、行番号順の列番号 `column`。同点順は不定。割当不能なら空、行がない場合は空の割当が1通り。

## 制約（適用条件）

- $N\leq M$。要素の絶対値は $\lfloor(\lfloor(2^{63}-1)/(8(N+1))\rfloor-1)/(2N+1)\rfloor$ 以下。
- Murty 法で接頭辞固定と辺禁止に分割し、各部分問題を長方形のハンガリー法で解く。時間は $O(KN^3M+KN\log(KN+2))$、空間は $O(NM+KN(N+M))$。$K$ と行数が小さい場合に向く。

検索例：最適・次善の割当、割当候補上位K件、Murty k-best rectangular assignment with forbidden edges.
