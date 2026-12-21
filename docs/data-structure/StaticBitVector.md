---
title: 静的ビット列の rank / select
documentation_of: ../../daily/data-structure/StaticBitVector.hpp
---

更新のない $0,1$ の列に対して、先頭からの出現回数や指定した出現順の位置を求める。

## API

- `StaticBitVector(bits)`：`vector<bool>` から構築。`get(i)` で点を参照。
- `rank(r, bit=true)`：$[0,r)$ のうち `bit` と一致する数。
- `select(k, bit=true)`：$0$ 始まりで $k$ 番目の `bit` の添字。足りなければ `size()`。順位超過は有効な入力なので、アサート失敗にはならない。
- `next(i, bit=true)`：$i$ 以上で最初に `bit` と一致する添字。なければ `size()`。

`rank` と `next` は境界 0 と $N$ を含めて指定できる。`rank(N,bit)` は全体の個数、`next(N,bit)` は $N$。
`get(i)` は $0\le i<N$ のみ有効。添字範囲は assert で検査し、例外による検査はしない。
`false` でゼロの照会に切り替えます。最終ワードの未使用ビットは列に含めません。

## 計算量

長さ $N$ として、構築 $O(N)$、領域 $O(\lceil N/64\rceil)$ ワード（空なら定数）。
点・rank は $O(1)$。select・next はワードを二分探索した後、そのワードの高々 63 個の下位ビットを落として位置を求めるため最悪 $O(\log N)$。$N\le1$、または該当位置がないときは $O(1)$。
