---
title: 最長の棒を二分する操作の後の順位長を求める
documentation_of: ../../daily/algorithm/LongestHalvingOrderStatistic.hpp
---

正の整数長の棒がある。最長の1本を同じ長さの2本に置き換える操作を $K$ 回行った後、長い順で第 $X$ 位の長さを求める。

## API

`eez::daily::longest_halving_order_statistic(lengths,steps,rank)`

長さを odd × 2^exponent として厳密に返す。odd は正の奇数、指数は負も可。 少なくとも1本。順位は1始まり。最終本数は uint64 に収まること。

**計算量：** 初期本数 $N$、処理した相異なる長さの組数 $G$、マップの最大サイズ $D$ として $O((N+G)\log(D+1)+D)$ 時間、$O(D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LongestHalvingOrderStatistic.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=longest_halving_order_statistic({5},1,2); assert(x.odd==5 && x.exponent==-1);
}
~~~

## 成立する理由

同じ長さをまとめ、最大キーの集団をまとめて半分へ移す。2の冪を分離すれば、比較は最高位の指数と正規化した仮数だけで正確に行える。K 回でなく異なる処理レベル数だけをたどる。

**関連問題：** [ABC424E](https://atcoder.jp/contests/abc424/tasks/abc424_e)
