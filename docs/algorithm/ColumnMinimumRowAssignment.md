---
title: 行内交換で各列の最小値の総和を最小にする
documentation_of: ../../daily/algorithm/ColumnMinimumRowAssignment.hpp
---

整数行列の各行を独立に並べ替える。完成した各列について最小値を一つずつ足した値が最小になる行列と、その総和を求める。

## API

`column_minimum_row_assignment(a)`。縦横正。重複値・負数も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColumnMinimumRowAssignment.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=column_minimum_row_assignment({{1,2},{9,8}});
    assert(r.minimum_sum==3);
}
~~~
{% endraw %}

## 正当性

各列の最小値を達成するセルは異なるので、全セル中で小さい方から W 個の総和が下限。W個を1個ずつ別々の列へ固定し、各行内の未配置値を空きへ詰めれば、選ばれていない値は下限の W 個以上なので達成する。

## 計算量・制約

$N=HW$。時間 $O(N\log N)$、領域 $O(N)$。
