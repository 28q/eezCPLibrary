---
title: 隣接二点の同時減算だけで全点を最少手数で揃える
documentation_of: ../../daily/algorithm/AdjacentPairDecrementEquality.hpp
---

非負整数列で隣接二点の値を同時に 1 減らす。負値を作らず全要素を同じにする最少回数と、各辺での回数を求める。

## API

`eez::daily::adjacent_pair_decrement_equality(a)`

最少手数、最後の共通値、辺ごとの回数。揃えられなければ `nullopt`。 入力に負値があれば `invalid_argument`。空列の共通値は便宜上 0。公式の「袋数」は手数の 2 倍。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentPairDecrementEquality.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=adjacent_pair_decrement_equality({8,10,5}); assert(p && p->steps==7 && p->level==3);
}
~~~

## 成立する理由

目標値を $h$、第 $i$ 辺の手数を $x_i$ とすると $x_i=a_i-h-x_{i-1}$。偶数番の辺では交代和から $h$ を引いた値、奇数番では交代和そのものになる。全てが非負で、最後の仮想辺が 0 になる範囲で $h$ を最大にすれば、取り去る総量が最小になる。最終値が非負なので、求めた全手はどの順で行っても負値を作らない。

**関連問題：** [USACO 2022 January Bronze Drought](https://usaco.org/index.php?page=viewproblem2&cpid=1181)
