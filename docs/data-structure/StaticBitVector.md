---
title: 静的ビット列の rank / select
documentation_of: ../../daily/data-structure/StaticBitVector.hpp
---

更新のない $0,1$ の列に対して、先頭からの出現回数や指定した出現順の位置を求める。

## API

- `StaticBitVector(bits)`：`vector<bool>` から構築。`get(i)` で点を参照。
- `rank(r, bit=true)`：$[0,r)$ のうち `bit` と一致する数。
- `select(k, bit=true)`：$0$ 始まりで $k$ 番目の `bit` の添字。足りなければ `size()`。
- `next(i, bit=true)`：$i$ 以上で最初に `bit` と一致する添字。なければ `size()`。

`rank` と `next` は $0\leq i\leq N$ の境界を受け付けます。
`false` でゼロの照会に切り替えます。最終ワードの未使用ビットは列に含めません。

## 計算量

長さ $N$ として、構築 $O(N)$、領域 $O(1+N/64)$ 語。
点・rank は $O(1)$、select・next はワードを二分探索してから位置を得るため $O(\log(2+N/64))$。
