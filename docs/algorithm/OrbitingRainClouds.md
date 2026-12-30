---
title: トーラス上の平行移動する点集合の加算・対角近傍加算・再配置
documentation_of: ../../daily/algorithm/OrbitingRainClouds.hpp
---

水量盤と初期雲と移動指示に対し、雲をトーラス上で一斉平行移動し、雨を1加える。着地点は盤内の水を含む対角隣接セル数の分だけさらに増やす。その時着地していない水量2以上のセルは水2を使って次の雲になる。最終状態を求める。

## API

`orbiting_rain_clouds(a,clouds,moves)`。初期水量は非負32ビット。cloudsは重複不可、movesは符号付き64ビットの行・列変位。移動だけが盤端をまたぎ、複製では盤端をまたがない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrbitingRainClouds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=orbiting_rain_clouds({{0,0},{0,0}},{{0,0}},{{0,1}});
    assert(r.water[0][1]==1&&r.clouds.empty());
}
~~~
{% endraw %}

## 正当性

ずらした雲をマークして雨の1を先に全て加える。複製を行うセルは既に雨で正なので、複製中に水の有無は変わらない。最後に着地点以外だけを見て2を消費すれば、同時更新の規則と一致する。

## 計算量・制約

$N=HW$、指示 $T$ 個で時間 $O(N+TN)$、領域 $O(N)$。結果が64ビット整数に収まる範囲。
