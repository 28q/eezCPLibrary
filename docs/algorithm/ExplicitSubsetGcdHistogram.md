---
title: 選んだ品の最大公約数ごとに部分集合の数を集計する
documentation_of: ../../daily/algorithm/ExplicitSubsetGcdHistogram.hpp
---

明示された小さな正整数の袋から空でない添字集合を選ぶ。 各正整数 $d$ について、選んだ値の最大公約数が $d$ に等しい場合の数を指定法で求める。

## API

`explicit_subset_gcd_histogram(a,mod=1000000007,dense_limit=2000000)`。法は正、出力の長さは最大値+1（空なら1）、添字0は常に0。最大値が上限を超すと例外。

~~~cpp
#include "daily/algorithm/ExplicitSubsetGcdHistogram.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,4,6}; auto v=explicit_subset_gcd_histogram(a); assert(v[2]==5 && v[4]==1 && v[6]==1);
}
~~~

## 正当性と計算量

値域を走査し、$d$ の倍数の個数を $c_d$ とする。これらから選ぶ空でない集合は $2^{c_d}-1$ 通りで、真の最大公約数の倍数関係に従って分類される。大きい $d$ から、真の最大公約数が $2d,3d,\ldots$ となった個数を差し引く。

最大値 $V$ に対して時間 $O(N+V\log(V+2))$、空間 $O(N+V)$。
