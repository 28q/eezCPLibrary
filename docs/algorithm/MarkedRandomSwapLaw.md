---
title: 無作為な二位置交換後の一マーカーの分布と期待位置
documentation_of: ../../daily/algorithm/MarkedRandomSwapLaw.hpp
---

一列の指定位置に一つマーカーがある。二つの位置を独立に一様抽出し、同位置なら何もせず、それ以外なら交換する操作を $K$ 回行う。マーカーの位置分布と期待位置を求める。

## API

`eez::daily::marked_random_swap_law(n,start,steps)`

開始点に残る確率、各指定他点にいる確率、0 始まりの期待位置を法 998244353 上で返す。 $N>0$ が法の倍数でないこと。$K$ は uint64_t。$N=1$ では他点の確率を 0 とする。

**計算量：** $O(\log(K+2))$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/MarkedRandomSwapLaw.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=marked_random_swap_law(2,0,1); assert(q.same==499122177 && q.other==q.same && q.mean==q.other);
}
~~~

## 成立する理由

一マーカーの交換では、各他点への移動確率が等しい。分布から一様分布を引いた差は一回ごとに $1-2/N$ 倍される。これを二乗法でべき乗すれば、他点を列挙せず全確率と期待値を得られる。

**関連問題：** [ABC360E](https://atcoder.jp/contests/abc360/tasks/abc360_e)
