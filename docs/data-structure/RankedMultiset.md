---
title: 順位照会つき多重集合
documentation_of: ../../daily/data-structure/RankedMultiset.hpp
---

あらかじめ挿入候補が与えられる多重集合に対し、要素を追加・削除し、現在の順位や指定順位の値を求める。

## API

- `RankedMultiset(universe)`：候補の `vector<T>` を渡す。集合自体は空で始まる。
- `insert(x)`、`erase_one(x)`、`count(x)`：１個を挿入／削除、現在の個数。登録のない挿入はエラーで、削除は存在しなければ `false`。
- `order_of_key(x)`：$x$ より小さい値の個数。`kth(k)`：重複込みで昇順の $0$ 始まりの $k$ 番目。範囲外なら `nullopt`。
- `predecessor(x)` / `successor(x)`：$x$ 未満の最大と、$x$ 以上の最小。なければ `nullopt`。
- `size()`：重複込みの要素数。照会に用いる値は登録不要です。

値は `<` により比較し、順序上同じキーは同一と扱います。
候補数を $U$ として構築 $O(U\log(U+1))$、各更新・照会 $O(\log(U+1))$、領域 $O(U)$。
