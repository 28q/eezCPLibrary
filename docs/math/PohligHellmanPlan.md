---
title: Pohlig–Hellman 法による離散対数
documentation_of: ../../daily/math/PohligHellmanPlan.hpp
---

## 問題

群の元 \(g\) と、その正確な位数 \(N=\prod_i p_i^{e_i}\) の素因数分解が与えられる。
各クエリの元 \(h\) に対して \(g^x=h\) を満たす \(0\le x<N\) を求める。
\(h\) が \(g\) の生成する部分群に属さなければ解なしとする。

位数全体に対する baby-step giant-step とは異なり、素数位数の表を使い回す。
\(N\) が大きくても素因数が小さければ、少ない表サイズで処理できる。

## API

- `PohligHellmanPlan(g,identity,multiply,factors,max_babies_per_prime=1000000,less={})`:
  群の積と単位元、相異なる素数と正整数指数の組を渡す。位数 \(N\) は
  `uint64_t` に収める。位数 \(1\) では因数リストは空。
- 元はコピー可能とし、`less` は同じ群の元が同値になる厳密弱順序
  （既定は `std::less<Element>`）。可換群に限定しない。
- `order()` は位数、`log(h)` は指数または `std::nullopt`。
  素数性そのものは検査しない。重複因数・不正指数・積の上限超過や、
  \(g^N\ne 1\) またはある \(p_i\) で \(g^{N/p_i}=1\) の場合を例外で知らせる。
- 位数 \(p_i\) の部分群に射影して、指数を底 \(p_i\) の一桁ずつ確定する。
  先に確定した素数冪の剰余を変えないよう補正し、最後に残りが単位元か検査する。

## 計算量

各表のサイズを \(B_i=\min(\lceil\sqrt{p_i}\rceil,B_{\max})\) とする。
前処理は \(O(\log(N+1)+\sum_i(\log N+B_i\log(B_i+1)))\) の群演算・比較、
空間は \(O(\sum_i B_i)\)。
クエリは \(O(1+\sum_i e_i(\log N+\lceil p_i/B_i\rceil\log(B_i+1)))\)。

## 使用例

~~~cpp
#include "daily/math/PohligHellmanPlan.hpp"
#include <cassert>
#include <cstdint>

int main() {
    using U=std::uint64_t;
    auto multiply=[](U x,U y){return x*y%97;};
    eez::daily::PohligHellmanPlan plan(U{5},U{1},multiply,{ {2,5},{3,1}});
    assert(plan.order()==96 && plan.log(7)==31);
}
~~~
