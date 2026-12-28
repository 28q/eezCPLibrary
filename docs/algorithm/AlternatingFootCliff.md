---
title: 左右の足を交互に置く足場盤の最小所要時間を求める
documentation_of: ../../daily/algorithm/AlternatingFootCliff.hpp
---

足場格子で左右どちらの足からも開始でき、以後交互に置く。右足は左足より右列で、両足のマンハッタン距離は3以下。着地点の滑り費用の総和を最小にする。

## API

`alternating_foot_cliff(board)`。S・Tは無料、Xは不可、数字1..9は費用。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingFootCliff.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("ST");assert(alternating_foot_cliff(b)==0);
}
~~~
{% endraw %}

## 正当性

次に置く足の位置は直前に置いた足の側と位置だけで決まる。これを状態とする非負辺グラフで最短距離を求める。

## 計算量・制約

時間 $O(HW\log(HW))$、空間 $O(HW)$。
