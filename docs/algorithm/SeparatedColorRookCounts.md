---
title: 白黒の飛車が互いを取れない配置を数える
documentation_of: ../../daily/algorithm/SeparatedColorRookCounts.hpp
---

長方形盤に同色内で区別しない黒と白の飛車を指定数置く。異色同士が飛車の1手で取り合わない配置数を求める。

## API

`separated_color_rook_counts(h,w,black,white)`。各辺50以下。各色0個も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SeparatedColorRookCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(separated_color_rook_counts(2,2,1,1)==4);
}
~~~
{% endraw %}

## 正当性

一つの行または列で両色が混在すれば、駒を順に見たとき隣り合う異色対が必ず攻撃し合う。黒の行列支持と白の行列支持を互いに素に選ぶ。固定支持の全ての行列を黒が使う配置を包除で数え、空き部分の任意のセルから白を選ぶ。

## 計算量・制約

$H,W\le50$。時間 $O(H^2W^2+HW)$、空間 $O(HW)$。法は固定。
