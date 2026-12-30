---
title: 積 a_i a_j = a_k を満たす順序付き添字三つ組の個数
documentation_of: ../../daily/algorithm/OrderedBagProductTriples.hpp
---

小さな正整数の袋があり、三つの添字を順序付きで選ぶ。同じ添字を何度使ってもよい。 積 $a_i a_j=a_k$ を満たす三つ組数を求める。

## API

`ordered_bag_product_triples(a,dense_limit=2000000)`。最大値が上限を超すと `length_error`。0は不正、空は0。数が64ビットを超すと `overflow_error`。

~~~cpp
#include "daily/algorithm/OrderedBagProductTriples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,2,2,4}; assert(ordered_bag_product_triples(a)==15);
}
~~~

## 正当性と計算量

値の出現回数を $f(x)$ とする。正の $u,v$ について添字の選び方は独立だから、寄与は $f(u)f(v)f(uv)$。積が最大値以下の組だけを掛け算で列挙し、因子の順序を保って足す。

最大値 $V$ に対し時間 $O(N+V\log(V+2))$、空間 $O(V)$。
