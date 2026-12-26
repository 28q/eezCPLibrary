---
title: 全区間和を開始位置順に並べた仮想列の範囲和
documentation_of: ../../daily/algorithm/FlattenedSubarraySumRows.hpp
---

開始位置の昇順、同じ開始位置なら終了位置の昇順に、全ての非空区間和を一列に並べる。展開せず、この長い列の指定範囲の和を求める。

## API

`eez::daily::FlattenedSubarraySumRows(a); size(); sum(l,r)`

仮想列の長さと、0始まり半開区間の符号付き64ビット和。 全区間にわたる絶対寄与上界 $\sum_i\lvert a_i\rvert(i+1)(N-i)$ が INT64_MAX/4 以下の入力を扱う。超過時は overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$ 時間・空間、和は $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/FlattenedSubarraySumRows.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    FlattenedSubarraySumRows s({1,2,5,10}); assert(s.size()==10 && s.sum(1,4)==29);
}
~~~

## 成立する理由

一つの始点の行の総和は隣の行の総和に、その点が繰り返し登場する分を足せば得られる。仮想位置までに終えた全行を三角数で二分し、最後の行の途中分は元の二重累積和から引く。

**関連問題：** [CF2026D](https://codeforces.com/contest/2026/problem/D)
