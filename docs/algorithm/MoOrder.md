---
title: Mo のアルゴリズム（左右の追加・削除）
documentation_of: ../../daily/algorithm/MoOrder.hpp
---

更新のない数列と半開区間の列に対して、窓の左右を 1 要素ずつ追加・削除しながら、各区間の答えを求める。

## API

- `mo_order(n,ranges)`：照会の入力上の番号を、処理する順に返す。区間は `span<const pair<int,int>>` で $0\le l\le r\le N$。
- `run_mo(n,ranges,state)`：呼び出し前に `state` を空区間 $[0,0)$ に対応する状態にします。
  `add_left(i)` / `add_right(i)` は新たに含める添字、
  `remove_left(i)` / `remove_right(i)` は取り除く添字を受け取ります。
  `answer(id)` は各照会を一度ずつ呼びます。`id` は処理順の番号ではなく元の入力番号です。
- `answer` は状態が表す区間を変えないこと。すべて答えた後にも `remove_left` が呼ばれ、最後の窓を空にします。

削除を直接扱えない状態なら、スナップショットで戻す `RollbackMo` を参照。

## 計算量

照会数 $Q$ として、並べ替え $O(Q\log Q)$（$Q\le1$ では定数時間）。
端を動かす回数は、最後に窓を空にする操作も含めて $O(N\sqrt Q)$。$Q=0$ ならコールバックはありません。
追加領域 $O(Q)$。照会処理自体に別途 $Q$ 回の `answer` が必要です。
