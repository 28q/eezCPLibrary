---
title: 過去版から分岐する順位付き多重集合
documentation_of: ../../daily/data-structure/PersistentRankedMultiset.hpp
---

登録済みキーに対し、過去の任意の多重集合の版から追加・削除して新しい版を作る。指定版で各キーの個数や指定順位の要素を求める。

## API

たとえば、同じ履歴から異なる荷物を追加した複数の分岐について、それぞれの重量中央値を求める。

- `PersistentRankedMultiset(keys,less)`：候補キーを登録し、空の版 $0$ を作る。
- `insert(v,key,amount=1)`：多重度を増やした新しい版番号を返します。未登録キーは `std::invalid_argument`、総数のあふれは `std::overflow_error`。
- `erase(v,key,amount=1)`：多重度を減らした新しい版番号を返します。個数不足・未登録なら `nullopt` で、版は作りません。
  どちらも登録済みキーへの `amount=0` は新しい版番号を発行し、多重集合は変えません。
- `size(v)` / `count(v,key)` / `order_of_key(v,key)`：要素総数・キーの個数・比較順で厳密に前の要素数。
- `kth(v,k)`：重複込みで $0$ 始まりの第 $k$ 要素。範囲外は `nullopt`。

`versions()` は初期版を含む版数。範囲外の版は `std::out_of_range`。
多重度・総数は `uint64_t`。比較は狭義弱順序で、比較上の同値を同じキーとします。
照会するキーは登録不要で、未登録キーの `count` は $0$。

## 計算量

登録に渡した候補数を $U$、異なるキー数を $V$ とすると、構築 $O(U\log U)$（$U\le1$ なら定数時間）。
更新は償却 $O(\log V)$、照会は $O(\log V)$（$V\le1$ なら定数時間）。
追加ノードは実際に多重度を変える成功更新あたり最大 $O(\log V)$（$V=1$ なら高々 1 個）。候補列に $O(U)$、各版番号の管理に $O(1)$ を使います。
