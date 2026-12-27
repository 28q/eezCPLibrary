---
title: 重み付き復元抽出で出現する種類数の分布を求める
documentation_of: ../../daily/algorithm/WeightedDrawDistinctTypes.hpp
---

各種類の非負整数重みが与えられる。重みに比例して独立に $K$ 回選ぶとき、異なる種類が各個数現れる確率を求める。

## API

`eez::daily::weighted_draw_distinct_types(weights,k,cap)`

指定した種類数上限までの確率を法 998244353 で返す。上限を超える確率は含まない。 重み和は正で法の倍数ではない。$0\le cap\le\min(N,K)$、$0\le K\le300$。$K=0$ の分布は {1}。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(cap+1)(K+1)^2)$ 時間、$O((cap+1)(K+1))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedDrawDistinctTypes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=weighted_draw_distinct_types({1,1},2,2); assert(q[1]==499122177 && q[2]==499122177);
}
~~~

## 成立する理由

種類ごとに使う回数 $t$ を選び、重みの $t$ 乗を $t!$ で割って積に寄与させる。最後に $K!$ を掛けると各出現順序を数え、総重みの $K$ 乗で割ると確率になる。

**関連問題：** [ABC243F](https://atcoder.jp/contests/abc243/tasks/abc243_f)
