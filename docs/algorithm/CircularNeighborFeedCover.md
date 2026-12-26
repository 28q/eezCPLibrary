---
title: 円環で自己と次点に配る購入で全点を最安被覆
documentation_of: ../../daily/algorithm/CircularNeighborFeedCover.hpp
---

円環の位置 $i$ で購入すると自身と次の点を満たす。各購入費用が与えられたとき、全点を満たす最小費用と購入位置を求める。

## API

`eez::daily::circular_neighbor_feed_cover(costs)`

最小費用と昇順の購入位置。 非負費用、空列なら費用 0。一点なら自身を買う。負費用は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/CircularNeighborFeedCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=circular_neighbor_feed_cover({2,3,4}); assert(p.cost==5);
}
~~~

## 成立する理由

隣り合う二点をともに不購入としてはならない、という局所条件である。先頭の購入有無を固定し、直前が購入済みかどうかで最小費用を更新する。末尾と先頭の境界条件を最後に調べ、最安解の親を逆にたどる。

**関連問題：** [ABC251E](https://atcoder.jp/contests/abc251/tasks/abc251_e)
