---
title: 全て異なる番号で指定された行最大・列最大を実現する
documentation_of: ../../daily/algorithm/DistinctMarginMaximumBoard.hpp
---

1 から HW をそれぞれ一度ずつ並べ、与えた列が各行の最大値、別の列が各列の最大値になる盤を一つ求める。

## API

`distinct_margin_maximum_board(row_max,col_max)`。正の行列数を指定する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctMarginMaximumBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=distinct_margin_maximum_board({4,3},{3,4}); assert(a && (*a)[0][1]==4);
}
~~~
{% endraw %}

## 正当性

大きい番号から置く。行列双方の最大に指定された値は交点に固定される。片方だけなら新しく使えるようになったその線のセルに置く。指定のない番号は既に両上限が有効な任意の空きセルに置け、将来の指定値は必ず以後に開く別の線へ入るので妨げない。

## 計算量・制約

時間・空間 $O(HW)$。
