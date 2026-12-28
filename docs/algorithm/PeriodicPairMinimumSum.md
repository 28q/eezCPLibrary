---
title: 異なる周期の二列を同期して小さい方を巨大な区間で足す
documentation_of: ../../daily/algorithm/PeriodicPairMinimumSum.hpp
---

周期列 $A,B$ が与えられる。先頭から $K$ 項について、対応する値の小さい方の和を求める。周期の最小公倍数は展開しない。

## API

`eez::daily::periodic_pair_minimum_sum(a,b,k)`

結果は 998244353 で割った非負剰余。二つの周期は非空の符号付き int 列、K は uint64_t。

**計算量：** $O((N+M)\log(N+M))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PeriodicPairMinimumSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(periodic_pair_minimum_sum({3,1,4},{1,5},5)==7);
}
~~~

## 成立する理由

A の同じ添字に対応する B の位置は N ずつ巡る軌道をなす。軌道を並べて全周と端数に分解し、A の値以下の B の個数・和を Fenwick 木で得れば、両者の min の寄与が求まる。

**関連問題：** [ABC438G](https://atcoder.jp/contests/abc438/tasks/abc438_g)
