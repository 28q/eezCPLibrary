---
title: 二つのマンハッタン距離球による有効セルの最大被覆数
documentation_of: ../../daily/algorithm/TwoDiamondFacilities.hpp
---

床と使用禁止セルの盤に、異なる床を二つ選んで設備を置く。いずれかからマンハッタン距離 D 以内の床の数を最大化する。障害物は距離の計算を遮らない。

## API

`two_diamond_facilities(g,d)`。床 `.`、使用禁止 `#`、$D\ge0$。床が2セル未満なら nullopt。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoDiamondFacilities.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=two_diamond_facilities({"..#.."},1);
    assert(p&&p->covered==4);
}
~~~
{% endraw %}

## 正当性

各配置候補に対し届く床の集合をビット列で作る。全ての異なる二位置を一度ずつ列挙し、二列のORの立ったビット数を取るため、重複を一度だけ数えた厳密な最適値になる。

## 計算量・制約

床数 $F$、64ビット語数 $B=\lceil F/64\rceil$ として時間 $O(HW+F^2 B)$、領域 $O(FB)$。施設数を入力として一般化した問題ではない。
