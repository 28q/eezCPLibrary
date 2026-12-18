---
title: Mo のアルゴリズム（左右の追加・削除）
documentation_of: ../../daily/algorithm/MoOrder.hpp
---

更新のない列と複数の半開区間が与えられる。
区間の左端・右端を一つ動かす操作で状態を更新できるとき、全区間の答えを求めるための処理順を決める。

## API

- `mo_order(n,ranges)`：照会の入力上の番号を、処理する順に返す。区間は `span<const pair<int,int>>` で $0\le l\le r\le N$。
- `run_mo(n,ranges,state)`：空区間から開始。状態の `add_left(i)`、`add_right(i)`、`remove_left(i)`、`remove_right(i)` で端を動かし、`answer(id)` で照会を処理する。
- `answer` は状態が表す区間を変えないこと。終了時に状態は空区間に戻ります。

削除を直接扱えない状態なら、スナップショットで戻す `RollbackMo` を参照。

## 計算量

照会数 $Q$ として、並べ替え $O(Q\log(Q+1))$、端の移動回数 $O(N\sqrt Q)$（$Q\ge1$）。
追加領域 $O(Q)$。照会処理自体に別途 $Q$ 回の `answer` が必要です。
