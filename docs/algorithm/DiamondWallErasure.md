---
title: 複数マンハッタン距離球によるセルの一括削除
documentation_of: ../../daily/algorithm/DiamondWallErasure.hpp
---

壁と床の盤で、指定中心からマンハッタン半径以内の壁をすべて消す。複数の消去を重ねた最終盤面を求める。既存の壁は消去を遮らない。

## API

`diamond_wall_erasure(g,brushes)`。盤は床 `.`・壁 `#`、各 `DiamondBrush{center,radius}` の半径は非負 int。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiamondWallErasure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((diamond_wall_erasure({"###","###"},{{{0,1},1}})==Bits{"...","#.#"}));
}
~~~
{% endraw %}

## 正当性

各中心の影響を $r-|i-x|-|j-y|$ と置く。全中心の最大値を計算すれば、非負のセルが消去対象。横を左右に、続いて縦を上下に一歩につき1を引いて伝播すると、マンハッタン距離の分離性により正確な最大値が得られる。

## 計算量・制約

中心数 $B$ として時間 $O(HW+B)$、領域 $O(HW)$（幅0は形状検査 $O(H)$）。
