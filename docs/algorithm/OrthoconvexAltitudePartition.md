---
title: 行と列で連続な二地域に分けて最大標高差を最小化する
documentation_of: ../../daily/algorithm/OrthoconvexAltitudePartition.hpp
---

標高盤を空でない二つの四連結地域に分ける。各行・列でも各地域が連続する。各地域内の標高差のうち大きい方を最小化する。

## API

`orthoconvex_altitude_partition(heights)`。高度はint32、答えはint64。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrthoconvexAltitudePartition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(orthoconvex_altitude_partition({{2,1,9},{1,8,8}})==1);
}
~~~
{% endraw %}

## 正当性

両地域が行・列の全てで連続で四連結なら、境界は盤の端と端を結ぶ単調な階段となる。境界が同じ行間・列間を逆方向にまたぐといずれかの地域が行または列で分断される。盤の上下左右を反転した四通りで、低い地域が左上に閉じる場合を試せばよい。許容幅 T が全体幅未満なら最大値と最小値は別地域。各行で低い領域に入れられる最大の接頭部分を求めて上の行の幅以下に切り詰め、外側の全セルが高い地域の下限以上かを検査する。

## 計算量・制約

$S=HW$、標高幅 $V$ として時間 $O(S\log(V+2))$、追加空間 $O(1)$。
