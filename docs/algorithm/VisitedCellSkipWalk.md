---
title: 通過済みの連続区間を飛び越える方位命令歩行
documentation_of: ../../daily/algorithm/VisitedCellSkipWalk.hpp
---

盤の寸法、出発点と方位命令列に対し、各命令で指定方向の最初の未訪問マスまで飛ぶ。盤外に出ず完走できるかと終点を求める。

## API

`visited_cell_skip_walk(h,w,start,commands)`。命令は NESW、盤を確保しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/VisitedCellSkipWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=visited_cell_skip_walk(2,4,{0,1},"ESWN"); assert(!p);
}
~~~
{% endraw %}

## 正当性

訪問マスを行と列の両方で極大な閉区間として保つ。現在地を含む区間の一つ先が、命令方向で最初の未訪問マスである。到着後は左右に隣接する区間だけを併合する。

## 計算量・制約

命令数 $L$ に対して時間 $O(L\log(L+2))$、空間 $O(L+1)$。
