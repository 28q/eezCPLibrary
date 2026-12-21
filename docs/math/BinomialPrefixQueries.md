---
title: 二項係数の前方和クエリ
documentation_of: ../../daily/math/BinomialPrefixQueries.hpp
---

複数の $(n,k)$ に対して、$\sum_{i=0}^{\min(n,k)}\binom ni$ の剰余を求める。

## API

- `binomial_prefix_queries(queries,p)`：クエリは `span<const pair<uint32_t,uint32_t>>`。答えは元の順序の `vector<uint32_t>`。
- $p$ は32ビット素数、すべての $n$ は $p$ 未満。$k\ge n$ も許す。$p=2$ にも対応する。素数でない法や $n\ge p$ は `std::invalid_argument`。空のクエリ列でも法を検査する。
- すべての照会を先に渡すオフライン処理。階乗と逆階乗の表を最大の $n$ まで確保するので、32ビットの法でも大きい $n$ ではメモリに注意。

## 計算量

最大の $n$ を $N$、クエリ数を $Q$ とし、$k$ をブロックに分けて各ブロック内を $n$ の昇順に処理する。$Q\ge2$ では時間 $O(N\sqrt Q+Q\log Q+\sqrt p)$、領域 $O(N+Q)$。$Q=1$ は $O(N+\sqrt p)$ 時間。空の照会列も法を検査するため $O(\sqrt p)$ 時間・定数領域。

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
