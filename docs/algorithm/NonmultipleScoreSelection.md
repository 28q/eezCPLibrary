---
title: 合計が指定の正整数の倍数でないように得点を選んで最大化する
documentation_of: ../../daily/algorithm/NonmultipleScoreSelection.hpp
---

各得点は非負整数で、使わない得点を任意に捨てられる。合計が正整数 $d$ の倍数ではないことを要求する。 可能なら最大得点と、捨てた添字（高々一個）を返す。

## API

`nonmultiple_score_selection(values,d)`。両方32ビット、要素数32ビット以下。解なしは `nullopt`。

~~~cpp
#include "daily/algorithm/NonmultipleScoreSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{10,3,7}; auto z=nonmultiple_score_selection(a,10); assert(z && z->sum==17 && z->discarded==1);
}
~~~

## 正当性と計算量

全得点の和が条件を満たすなら全部使う。和が $d$ の倍数なら、捨てる側に少なくとも一個は $d$ の非倍数が必要。その中の最小の得点だけ捨てれば条件を満たし、損失も最小になる。

時間 $O(N)$、空間 $O(1)$。
