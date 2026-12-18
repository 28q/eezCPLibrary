---
title: 部分集合和の個数と復元
documentation_of: ../../daily/dp/MeetInMiddleSubsetSum.hpp
---

整数列と閉区間が与えられる。要素の添字の部分集合で、要素の和が区間内に入るものの個数を求める。

## API

- `MeetInMiddleSubsetSum(a)`：整数列 $a$ を前処理。
- `count(lo, hi)`：和が閉区間 $[lo,hi]$ に入る部分集合の個数。空集合を含み、同値要素も添字で区別する。
- `count(target)`：和が `target` に等しい個数。
- `find(target)`：該当する部分集合1つを添字ビットマスクで返す。なければ `std::nullopt`。

## 制約（適用条件）

- $N\leq 44$。左右各半分のすべての部分集合和は符号付き64ビット整数に収まるとする。
- 前処理と各照会は $O(N2^{\lceil N/2\rceil})$ 時間、空間は $O(2^{\lceil N/2\rceil})$（$N\geq1$）。
