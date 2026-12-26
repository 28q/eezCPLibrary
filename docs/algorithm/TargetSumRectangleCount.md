---
title: 和が指定値になる非空長方形を数える
documentation_of: ../../daily/algorithm/TargetSumRectangleCount.hpp
---

符号付き整数盤と目標値 K に対し、マスの総和がちょうど K になる非空の軸平行長方形の個数を求める。

## API

`target_sum_rectangle_count(a,k)`。非負盤ではスライド二ポインタ、負値を含む場合は接頭和の頻度表に切り替える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TargetSumRectangleCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(target_sum_rectangle_count({{1,-1},{0,0}},0)==5);
}
~~~
{% endraw %}

## 正当性

二つの行境界を固定すると一次元部分列和になる。非負なら和が K 以下と K−1 以下の二つの窓数の差が答え。負値があれば現在接頭和と K の差が過去に何回現れたかを数える。

## 計算量・制約

$a=\min(H,W), b=\max(H,W)$ として非負盤は時間 $O(a^2 b)$、一般盤は期待 $O(a^2 b)$、空間 $O(b)$。
