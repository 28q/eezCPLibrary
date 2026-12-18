---
title: 添字付き優先度付きキュー
documentation_of: ../../daily/data-structure/IndexedPriorityQueue.hpp
---

項目を一意な添字で識別し、追加、優先度の変更、個別の削除が与えられる。
現在優先度が最も高い項目の添字と値を求める。

## API

- `IndexedPriorityQueue<T, Compare>(n, comp)`：有効な添字は $[0,N)$。比較省略時は最小値優先。
- `set(id,key)`：未登録なら追加、登録済みなら更新。優先度の増減の両方に対応します。
- `get(id)`：`const std::optional<T>&` を返し、未登録なら値なし。返る参照はスナップショットではなく、同じ ID の `set`・`erase` を反映します。`contains(id)` は登録有無。
  `erase(id)` は削除し、未登録なら `false`。
- `top_id()`：空でないときの先頭添字。値を参照するには `get(top_id())`。
  `pop()` は先頭を取り除いて `{id,key}` を返します。同順位なら小さい添字を優先します。
- `size()`、`empty()`：登録件数と空判定。

比較関数は狭義弱順序で `const` から呼び出せること。範囲外の添字は `std::out_of_range`。空のキューでの `top_id()`・`pop()` は `assert` の対象で、例外による検査ではありません。

## 計算量

構築・領域は添字の上限 $N$ に対して $O(N)$。
登録数を $M$ として、追加・変更・削除・取り出しは $O(\log M)$（更新前後で大きい方の $M$ を取り、$M\le1$ では定数時間）。その他は $O(1)$。
既存キーの古いコピーはヒープに残りません。
