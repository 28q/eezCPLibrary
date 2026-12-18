---
title: 増減する区間の交差をID付きで列挙
documentation_of: ../../daily/data-structure/IntervalOverlapIndex.hpp
---

座標を事前に知らない半開区間が追加・削除される。指定区間と正の長さで交わる区間を、ID付きで求める。

## API

- `IntervalOverlapIndex(seed)`：空状態から開始する。seed は省略可。
- `insert(l,r)`：非空の半開区間を追加し、入力発行順の $0$ 始まりの ID を返します。削除した ID は再利用しない。新規 ID を発行できなくなった場合は `std::length_error`。
  `erase(id)` は存在する ID を削除したときのみ真。`size()` は現在の区間数。
- `first_overlap(l,r)`：$[l,r)$ と正の長さで交わる左端・ID の辞書順で最初の区間。なければ `nullopt`。
- `overlaps(l,r,limit)`：交差する区間を最大 `limit` 件まで、左端・ID 順で返す。省略時は全件。
- 区間の情報は `{begin,end,id}`。同一座標の別区間も区別できる。照会境界の事前登録は不要。

端で触れるだけの区間は含めない。空の照会や `limit=0` は空列。ただし逆転した照会境界は `limit=0` でも例外。
  挿入は $l<r$、照会は $l\le r$ が必要で、違反時は `std::invalid_argument`。座標は `int64_t`。

## 計算量

有効区間数 $N$ で追加・削除は期待 $O(1+\log(N+1))$、実際に $K$ 件を返す照会は期待 $O((K+1)(1+\log(N+1)))$。空の照会区間や出力要求 0 は定数時間。
領域は $O(N+1)$（出力を除く）。乱数木が偏ると更新・照会とも最悪 $O(N+1)$。固定 seed を狙った操作列に対して均衡は保証しません。
