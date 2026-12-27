---
title: 隣接値が異なる盤から一つの厳密ピークを探す
documentation_of: ../../daily/algorithm/StrictGridPeakSearch.hpp
---

辺で接する二セルの値が常に異なる整数盤から、盤内の全ての四近傍より厳密に大きいセルを一つ求める。盤外には値がない。

## API

`strict_grid_peak_search(board,check_precondition=false)`。高速版は隣接不等を前提とする。trueで全ての隣接対を先に検査。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StrictGridPeakSearch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{1,4},{3,2}}; auto p=strict_grid_peak_search(a,true); assert(p && a[p->r][p->c]>=3);
}
~~~
{% endraw %}

## 正当性

長い軸の中央の短辺を走査して最大位置を選ぶ。隣のスライスにより大きい値があればそちらに進む。調べたスライスの最大値より大きい側を残すため、切り捨て境界を越えずに昇れるピークが残る。両側が低ければ選んだ位置がピーク。

## 計算量・制約

矩形形状検査を含め時間 $O(H+\min(H,W)\log(\max(H,W)+1))$、追加空間 $O(1)$。隣接の全検査を選ぶと $O(HW)$。
