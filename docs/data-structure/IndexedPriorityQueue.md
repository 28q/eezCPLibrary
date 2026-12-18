---
title: 添字付き優先度付きキュー
documentation_of: ../../daily/data-structure/IndexedPriorityQueue.hpp
---

項目を一意な添字で識別し、追加、優先度の変更、個別の削除が与えられる。
現在優先度が最も高い項目の添字と値を求める。

## API

- `IndexedPriorityQueue<T, Compare>(n, comp)`：有効な添字は $[0,N)$。比較省略時は最小値優先。
- `set(id,key)`：未登録なら追加、登録済みなら更新。優先度の増減の両方に対応します。
- `get(id)`、`contains(id)`：添字の登録値と登録有無。`erase(id)` は削除し、未登録なら `false`。
- `top_id()`、`pop()`：空でないときの先頭添字と、先頭を除去した結果の `{id,key}`。同順位なら小さい添字を優先します。
- `size()`、`empty()`：登録件数と空判定。

## 計算量

構築・領域 $O(N)$、追加・変更・削除・取り出し $O(\log(N+1))$、その他 $O(1)$。
既存キーの古いコピーはヒープに残りません。
