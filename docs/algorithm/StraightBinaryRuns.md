---
title: 四つの軸方向で最長の1の連続列と両端を求める
documentation_of: ../../daily/algorithm/StraightBinaryRuns.hpp
---

0/1盤の横・縦・両対角線上で、連続する1の最長区間を各方向について求める。

## API

`straight_binary_runs(board)`。方向は右・下・右下・左下。空ランの両端は(-1,-1)。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StraightBinaryRuns.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("01");b.emplace_back("10");assert(straight_binary_runs(b)[3].length==2);
}
~~~
{% endraw %}

## 正当性

直線上の直前セルが1なら途中点なので走査しない。極大ランは各方向の始点から一度だけ訪れる。

## 計算量・制約

時間 $O(HW)$、補助空間 $O(1)$。
