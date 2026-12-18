---
title: ID で更新できる両端優先度キュー
documentation_of: ../../daily/data-structure/IndexedMinMaxQueue.hpp
---

空き枠を含む $N$ 個の ID と、各 ID のキーの登録・置換・削除が与えられる。
登録中のキーの最小側と最大側を照会し、どちらからでも取り出す。

キーが同値の場合は、最小側・最大側ともに ID の小さいものを選ぶ。

## API

- `IndexedMinMaxQueue<Key>(n,less)`： $0$ 以上 $N$ 未満の空き ID を作る。
- `IndexedMinMaxQueue<Key>(items,less)`： `vector<optional<Key>>` の添字を ID とし、値のある枠を初期状態に入れる。
- `set(id,key)`：空き ID を登録するか、既存 ID のキーを置換する。
- `erase(id)`：指定 ID を削除する。空き ID なら `false`。
- `extract(id)`：指定 ID のキーを取り出して削除する。空き ID なら `nullopt`。
- `min_id()`、`max_id()`：各端の ID。空なら `nullopt`。
- `pop_min()`、`pop_max()`：各端を選び、 `{id,key}` を取り出す。空なら `nullopt`。
- `size()`、`empty()`、`capacity()`、`contains(id)`、`get(id)`：登録数、空判定、枠数、登録判定、キーの参照。

削除した ID は再利用可能。範囲外の ID は例外を投げる。
`less` の既定値は `std::less<>`。狭義弱順序で、比較やキーのムーブは例外を投げないものとする。
キーはコピー不要で、ムーブのみの型も扱える。

## 計算量

容量 $N$ に対して、初期化・領域は $O(N)$。
位置の照会および両端の参照は $O(1)$。登録・更新・削除・取り出しは $O(\log(M+1))$、 $M$ は登録中の件数。

一つのキーテーブルを二つの二分ヒープから参照し、各ヒープで ID の位置を逆引きする。
キーの保存は一度だけ。両端が必要だが ID での更新は不要なら `MinMaxHeap` でも足りる。

[Library Checker: Double-Ended Priority Queue](https://judge.yosupo.jp/problem/double_ended_priority_queue) は、
各挿入に ID を割り当てて両端を取り出す場合に対応する。
