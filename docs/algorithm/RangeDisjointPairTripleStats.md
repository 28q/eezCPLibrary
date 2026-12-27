---
title: 区間内で作れる同値ペアの最大数と同値三点組の数
documentation_of: ../../daily/algorithm/RangeDisjointPairTripleStats.hpp
---

整数列の複数区間について、同じ値の二点を重ならずに組む最大組数、および同じ値を持つ相異なる三添字の選び方を求める。

## API

`eez::daily::range_disjoint_pair_triple_stats(a,ranges)`

disjoint_pairs は使い回し不可のペア数、equal_triples はすべての同値三つ組の個数。 区間は 0 始まり半開。三つ組が uint64_t に収まるよう $N\le4\times10^6$。

**計算量：** $Q$ 件として $O(N\log N+Q\log Q+N\sqrt Q+Q)$ 時間、$O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RangeDisjointPairTripleStats.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=range_disjoint_pair_triple_stats({1,1,1,1,2},{ {0,5} }); assert(v[0].disjoint_pairs==2 && v[0].equal_triples==4);
}
~~~

## 成立する理由

Mo 順で区間端を動かす。一色の頻度が $c$ から一つ増える時、新規ペアは $c$ が奇数のときだけ 1、新規三つ組は既存 $c$ 個から二点選ぶ個数。除去は逆向きで同じ増分を引く。

**関連問題：** [ABC242G](https://atcoder.jp/contests/abc242/tasks/abc242_g)
