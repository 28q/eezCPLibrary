---
title: 未登録のキーを扱う順位付き多重集合
documentation_of: ../../daily/data-structure/BucketMultiset.hpp
---

キーの挿入・削除がオンラインで与えられる。指定キーより前の要素数や、順序で $k$ 番目の要素を求める。

## API

- `BucketMultiset<T>(less)`：空の集合。配列 `a` からの構築も可能。
- `insert(x)` / `erase_one(x)`：重複込みの追加・1個削除。不在の削除は `false`。
- `rank(x)` / `upper_rank(x)`：比較順で厳密に前／後でない要素数。`count(x)`：同値の個数。
- `kth(k)`：$0$ 始まりの $k$ 番目。`lower_bound(x)`、`upper_bound(x)`：比較順の境界。
  範囲外や該当なしは `std::nullopt`。

比較は狭義弱順序。キーを事前登録する必要はない。
値のコピー・移動・比較の費用は各 $O(1)$ とする。コンテナ内部への参照は返さない。

## 計算量

初期配列を長さ $N$ として構築 $O(N\log N)$。空からは $O(1)$。
現在の要素数を $N$ として照会・更新は $O(1+\sqrt N)$（更新は償却）、領域 $O(N)$。
