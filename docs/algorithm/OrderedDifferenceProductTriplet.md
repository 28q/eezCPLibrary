---
title: 順序付き三点で前二点の差と末尾値の積を最大化する
documentation_of: ../../daily/algorithm/OrderedDifferenceProductTriplet.hpp
---

整数列に対して、$i<j<k$ を満たす三点の得点 $(a_i-a_j)a_k$ の最大値と添字を求める。

## API

`eez::daily::ordered_difference_product_triplet(a)`

同点なら辞書順最小の 0 始まり添字を返す。 負の最大値もそのまま返す。三点に満たないときは nullopt。原題の表示値は最大値と 0 の大きい方。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedDifferenceProductTriplet.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=ordered_difference_product_triplet({3,-2,-4,5}); assert(q && q->score==35 && q->indices[1]==2);
}
~~~

## 成立する理由

各終端の前で取れる差の最小・最大とその最初の証人を保持する。正の終端は最大差、負なら最小差、0 なら最初の二点を使う。差の更新はそれ以前の値の両極だけで足りる。

**関連問題：** [LC2874](https://leetcode.com/problems/maximum-value-of-an-ordered-triplet-ii/)
