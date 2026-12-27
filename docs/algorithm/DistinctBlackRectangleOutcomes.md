---
title: 一回の黒長方形塗りでできる異なる盤面数を数える
documentation_of: ../../daily/algorithm/DistinctBlackRectangleOutcomes.hpp
---

0/1盤の軸平行長方形を高々一回すべて1にする。既に1の部分を余分に塗っただけの結果は同じ盤として、異なる最終状態の数を求める。

## API

`distinct_black_rectangle_outcomes(bits)`。0が新しく塗れる白セル。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctBlackRectangleOutcomes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("01"); b.emplace_back("11");
    assert(distinct_black_rectangle_outcomes(b)==2);
}
~~~
{% endraw %}

## 正当性

変化した非空セル集合を囲む最小長方形は一意で、上下左右の各辺に少なくとも1つ元の0があることが必要十分。上下端を固定し、各右端までに上・下の0を最後に見た列の小さい方までを左端候補とする。左右端の列が帯内に0を含むかも調べれば、各結果を一度だけ数えられる。

## 計算量・制約

時間 $O(HW\min(H,W))$、補助空間 $O(\max(H,W))$。
