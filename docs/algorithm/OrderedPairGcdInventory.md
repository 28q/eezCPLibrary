---
title: 全順序対の GCD 表から元の多重集合を復元する
documentation_of: ../../daily/algorithm/OrderedPairGcdInventory.hpp
---

非負整数の多重集合 $P$ から、**対角を含む全順序対**について $\gcd(P_i,P_j)$ を一つずつ書き出し、順番を消す。与えられた多重集合 $Q$ がこの操作で生成できるかを判定し、可能なら元の $P$ を復元する。

## API

`eez::daily::recover_ordered_gcd_bag(table)` に、順不同の表を `std::span<const std::uint32_t>` で渡す。元の値を降順に並べたベクタを返し、不可能なら `std::nullopt`。元の順序は表からは決まらない。重複と 0 を許し、空表は空のベクタに復元する。正の値のみの例は [Codeforces 582A — GCD Table](https://codeforces.com/problemset/problem/582/A)。

~~~cpp
#include "daily/algorithm/OrderedPairGcdInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using A = std::vector<std::uint32_t>;
    const A q{0, 6, 10, 10, 2, 2, 6, 10, 6};
    auto p = eez::daily::recover_ordered_gcd_bag(q);
    assert(p && *p == (A{10, 6, 0}));
    assert(!eez::daily::recover_ordered_gcd_bag(A{0, 0, 1, 1}));
}
~~~

## 正当性と計算量

元の個数を $N$、0 の個数を $Z$ とすれば、表の要素数は $N^2$ で、0 は $Z^2$ 個ある。どちらかが平方数でないなら不可能。

復元済みの正数どうしの順序対、復元済みの正数と 0 の間の順序対、および全ての 0 同士の対を表から除いておく。残りの最大値 $x$ は未復元の正数の最大値に等しい。その数自身の対角が残っており、未復元の数が関わる GCD はそれを超えないからである。そこで対角と 0 との組を合わせて $x$ を $1+2Z$ 個取り除き、既知の各正数 $y$ に対して $\gcd(x,y)$ を 2 個取り除く。不足が出れば不可能。この過程は元の値を一意に決め、最後に表を過不足なく使い切れば生成可能である。

表の相異なる値の数を $D$、最大値を $V$ とすると時間 $O(N^2(\log D+\log V))$、入力を除く空間 $O(N+D)$。計算量表記では対数の引数は最低 2 とする。
