---
title: 選んだ二数の和が禁止値にならないように相異なる正整数を選び総和を最小化する
documentation_of: ../../daily/algorithm/MinimumForbiddenPairSum.hpp
---

相異なる正整数を $N$ 個作る。異なる二数の和が指定した $T$ と等しくならないことを要求する。 最小の和と、それを作る高々二本の連続整数区間を求める。

## API

`minimum_forbidden_pair_sum(n,t)`。$N,T$ は非負32ビット。結果は厳密64ビット合計と、選んだ整数の閉区間。

~~~cpp
#include "daily/algorithm/MinimumForbiddenPairSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=minimum_forbidden_pair_sum(4,5); assert(a.sum==14 && a.ranges.size()==2);
}
~~~

## 正当性と計算量

1以上 $T$ 未満では $x$ と $T-x$ が対をなし、片方しか使えない。各対からは小さい方に取り替えて損しない。偶数 $T$ の中央は同じ数を二度使わないため安全。従って小さい順に $1,\ldots,\lfloor T/2\rfloor$、不足分に $T,T+1,\ldots$ を選ぶ。$T\le1$ のときは全数安全。

時間 $O(1)$、空間 $O(1)$。
