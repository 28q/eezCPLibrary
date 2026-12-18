---
title: 二項係数の前方和クエリ
documentation_of: ../../daily/math/BinomialPrefixQueries.hpp
---

複数の $(n,k)$ に対して、$\sum_{i=0}^{\min(n,k)}\binom ni$ の剰余を求める。

## API

- `binomial_prefix_queries(queries,p)`：クエリは `pair<uint32_t,uint32_t>` の配列。元の順序で答えを返す。
- $p$ は32ビット素数、すべての $n$ は $p$ 未満。$k\ge n$ も許す。$p=2$ にも対応する。
- すべての照会を先に渡すオフライン処理。

## 計算量

最大の $n$ を $N$、クエリ数を $Q$ とし、$k$ をブロックに分けて各ブロック内を $n$ の昇順に処理する。時間 $O((N+1)(1+\sqrt Q)+Q\log(Q+1)+\sqrt p)$、領域 $O(N+Q+1)$。

~~~cpp
#include "daily/math/BinomialPrefixQueries.hpp"
#include <cassert>
int main() {
    std::vector<std::pair<unsigned,unsigned>> q;
    q.emplace_back(4,2);q.emplace_back(4,7);
    const auto a=eez::daily::binomial_prefix_queries(q,101);
    assert(a[0]==11 && a[1]==16);
}
~~~
