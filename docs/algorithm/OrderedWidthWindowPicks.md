---
title: 順序付きの指定幅を持つ互いに素な窓を最大和で選ぶ
documentation_of: ../../daily/algorithm/OrderedWidthWindowPicks.hpp
---

整数列と幅の列が与えられる。左から指定された幅を持つ連続区間を重ならないように一つずつ選び、全選択要素の和を最大化する。

## API

`eez::daily::ordered_width_window_picks(values,widths)`

最大和と各窓の開始位置を返す。同じ和なら開始位置列が辞書順最小。不可能なら nullopt。 各幅は正。窓同士が隣接してもよい。幅列が空なら得点 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 窓数 $K>0$ として $O(NK)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedWidthWindowPicks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=ordered_width_window_picks({1,2,1,2,6,7,5,1},{2,2,2}); assert((q && q->starts==std::vector<int>{0,3,5}));
}
~~~

## 成立する理由

現在位置で次の窓を置く場合と開始を一つ遅らせる場合を比較する。後ろから DP し、同点では今置く方を選ぶと辞書順最小の開始位置を復元できる。

**関連問題：** [LC689](https://leetcode.com/problems/maximum-sum-of-3-non-overlapping-subarrays/)
