---
title: 各ブロックを並べ替えて累積和が B の倍数となる境界数を最大化
documentation_of: ../../daily/algorithm/FreshBatchServiceOrders.hpp
---

一箱には $B$ 個の菓子が入り、空になると次の箱を開ける。グループの客を連続して接客し、グループ順だけを自由に決める。 グループ開始時に箱の残りがない回数の最大値と、その順番を求める。

## API

`fresh_batch_service_orders(sizes,b,state_limit=2000000)`。組人数は正32ビット、箱サイズは1..64。余り別件数の混合基数状態数が上限超なら `length_error`。返値は `happy,order`。

~~~cpp
#include "daily/algorithm/FreshBatchServiceOrders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,2,3,4,5,6}; auto p=fresh_batch_service_orders(a,3); assert(p.happy==4 && p.order.size()==6);
}
~~~

## 正当性と計算量

人数が $B$ の倍数のグループは先頭で全て満足させてよい（後から移しても以後の箱位置は変わらない）。他は人数の余りのみで次の箱位置が決まる。余りごとの使用数を状態にし、使った総人数の剰余が0なら次に置く一組で1点得る。全状態を使用数の増える順に緩和し、最後の追加を逆に辿る。

余り $r$ の件数を $c_r$、$S=\prod_{r=1}^{B-1}(c_r+1)$ として時間 $O(N+BS)$、空間 $O(N+B+S)$。
