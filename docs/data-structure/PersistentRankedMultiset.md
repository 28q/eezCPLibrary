---
title: 過去版から分岐する順位付き多重集合
documentation_of: ../../daily/data-structure/PersistentRankedMultiset.hpp
---

登録済みキーに対し、過去の任意の多重集合の版から追加・削除して新しい版を作る。指定版で各キーの個数や指定順位の要素を求める。

## API

たとえば、同じ履歴から異なる荷物を追加した複数の分岐について、それぞれの重量中央値を求める。

- `PersistentRankedMultiset(keys,less)`：候補キーを登録し、空の版 $0$ を作る。
- `insert(v,key,amount)`：登録キーの多重度を増やした版を返す。`erase(v,key,amount)`：減らした版を返す。個数不足・未登録なら `nullopt`。
- `size(v)` / `count(v,key)` / `order_of_key(v,key)`：要素総数・キーの個数・比較順で厳密に前の要素数。
- `kth(v,k)`：重複込みで $0$ 始まりの第 $k$ 要素。範囲外は `nullopt`。

多重度は `uint64_t`。比較上の同値を同じキーとする。

## 計算量

登録キー数 $V$ に対して、登録 $O(V\log V)$、更新・照会 $O(\log V)$、追加ノード数も更新あたり $O(\log V)$（$V\ge 2$）。
版番号管理と、構築中のキー列に別途それぞれ線形の領域を使う。
