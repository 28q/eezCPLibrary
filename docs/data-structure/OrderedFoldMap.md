---
title: 未登録キーで作る順序付き区間積マップ
documentation_of: ../../daily/data-structure/OrderedFoldMap.hpp
---

比較可能なキーへの値代入・削除が与えられる。指定キー範囲の値をキー順で集約し、指定順位のキーと値を求める。

## API

- `OrderedFoldMap<Key,T,Op,Less>(identity,op,less,seed)`：空のマップを作る。キーの事前登録は不要。
- `set(key,value)` / `erase(key)` / `find(key)`：代入、削除、点の検索。不在なら検索結果は `nullptr`。
- `range_fold(lo,hi)`：比較順の $[lo,hi)$ に含まれる値を順番どおり集約。`all_fold()`：全体。
- `order_of_key(key)`：比較順で厳密に前の要素数。`kth(i)`：$0$ 始まりの順位の `pair`。なければ `std::nullopt`。

キーは狭義弱順序、集約は結合的で両側単位元があること。例えばアフィン写像の順番どおりの合成を扱える。
比較上等しいキーへの再代入は同じ要素を変更する。固定 seed を操作列が狙って選ぶ場合に均衡は保証しない。

## 計算量

要素数 $N$ で更新・照会は期待 $O(1+\log N)$、全体集約は $O(1)$。領域は $O(N)$。
各比較、値のコピー、集約演算の費用を定数とした場合。
