---
title: 順位照会つき多重集合
documentation_of: ../../daily/data-structure/RankedMultiset.hpp
---

あらかじめ挿入候補が与えられる多重集合に対し、要素を追加・削除し、現在の順位や指定順位の値を求める。

## API

- `RankedMultiset(universe)`：候補の `vector<T>` を渡します。候補の重複を除いて登録し、集合自体は空で始まります。
- `insert(x)`、`erase_one(x)`、`count(x)`：1 個を挿入／削除、現在の個数。未登録の挿入は `std::out_of_range`、未登録や個数 $0$ の削除は `false`。
- `order_of_key(x)`：$x$ より小さい値の個数。`kth(k)`：重複込みで昇順の $0$ 始まりの $k$ 番目。範囲外なら `nullopt`。
- `predecessor(x)` / `successor(x)`：$x$ 未満の最大と、$x$ 以上の最小。なければ `nullopt`。
- `size()`：重複込みの要素数。照会に用いる値は登録不要です。

比較 `<` は狭義弱順序です。等値を順序上の同値とし、順位照会では登録候補から選んだ代表値を返します。
個数の型は `uint64_t`。挿入で全体が上限を超える場合は `std::overflow_error`。

## 計算量

候補数を $U$、異なる候補数を $D$ として、構築 $O(U\log U)$、更新・順位・個数照会 $O(\log D)$、`size()` は $O(1)$。
$U\le1$ の構築と $D\le1$ の操作は定数時間。保持領域は $O(U)$。
