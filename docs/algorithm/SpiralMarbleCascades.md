---
title: 螺旋順の一次元列の削除・同値連続区間消去・ランレングス置換
documentation_of: ../../daily/algorithm/SpiralMarbleCascades.hpp
---

奇数辺の正方形の中心から左・下・右・上を巻く順でセルに玉が並ぶ。中心から指定方向の指定距離までを消し、寄せた後4個以上の同色群を同時消去し、安定した列を「群長、色」の対に変換する。

## API

`spiral_marble_cascades(a,spells)`。0＝空、1..3＝色。中心は0。各手は (方向,距離)、上0・右1・下2・左3、距離は中心から端まで。直線で直接消した玉は連鎖得点に含まない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SpiralMarbleCascades.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=spiral_marble_cascades({{0,0,0},{1,0,0},{1,1,1}},{{0,0}});
    assert(b.exploded[1]==4);
}
~~~
{% endraw %}

## 正当性

盤面と渦巻き順序の全単射を先に作る。直線消去後の非零列を走査し、各回の開始時点の長い群を一斉に除く。最終段階では安定列の群長が3以下なので変換しても色は1..3に収まる。末尾は盤容量で打ち切る。

## 計算量・制約

セル数 $S=N^2$、手数 $Q$ に対し、時間 $O(S+QS^2)$、領域 $O(S)$。各連鎖で4個以上消える。色別個数は int64 内。
