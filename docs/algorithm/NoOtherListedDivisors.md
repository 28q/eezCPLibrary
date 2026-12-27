---
title: 他のどの入力値でも割り切れない品の添字を列挙する
documentation_of: ../../daily/algorithm/NoOtherListedDivisors.hpp
---

正整数列が与えられる。ある添字の値が、別の添字の値の倍数ならその品を除く。同じ値が二回あれば両方を除く。 除かれなかった元の添字を昇順に返す。

## API

`no_other_listed_divisors(a)`。値は1以上100万以下。要素数は `size_t`、空入力は空。

~~~cpp
#include "daily/algorithm/NoOtherListedDivisors.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,3,4,3,7}; assert((no_other_listed_divisors(a)==std::vector<std::size_t>{0,4}));
}
~~~

## 正当性と計算量

値別の出現数を0・1・複数に分類する。各出現値 $d$ に対して $2d,3d,\ldots$ を印付けすれば、異なる他値が割り切る値をちょうど除外できる。残りについて出現数が1かを確認する。

最大値 $V$ に対して時間 $O(N+V\log(V+2))$、空間 $O(N+V)$。
