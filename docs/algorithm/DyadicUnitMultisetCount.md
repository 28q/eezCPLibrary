---
title: 二の非負冪の逆数をちょうど指定個数足して整数になる多重集合を数える
documentation_of: ../../daily/algorithm/DyadicUnitMultisetCount.hpp
---

各要素が $1,1/2,1/4,\ldots$ のいずれかである多重集合を考える。個数 $N$ と目標の整数和 $K$ が与えられる。 条件を満たす異なる多重集合の個数を指定した法で返す。

## API

`dyadic_unit_multiset_count(n,k,mod=998244353)`。$N$ は3000以下、$K$ は非負32ビット、法は正、合成数可。

~~~cpp
#include "daily/algorithm/DyadicUnitMultisetCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(dyadic_unit_multiset_count(4,2)==2);
}
~~~

## 正当性と計算量

1を含むなら一つ取り去ると $(N-1,K-1)$。含まないなら全要素を倍にして $(N,2K)$ の任意の解との全単射がある。$K>N$ なら0なので、同一の $N$ では $K$ の降順に更新すればよい。空多重集合が和0を作る唯一の解。

時間 $O(N^2)$、空間 $O(N)$。
