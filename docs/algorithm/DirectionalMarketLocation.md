---
title: 方向別半平面の支持数が最大の格子点
documentation_of: ../../daily/algorithm/DirectionalMarketLocation.hpp
---

0からQまでの格子座標と、各人の位置・方位に対し、その人より厳密に東・西・北・南のうち指定側にある格子点を1点支持するとする。支持数最大の点を辞書順最小で求める。

## API

`directional_market_location(q,voters)`。北は y 増加、東は x 増加。返値は x 優先でタイを解決する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DirectionalMarketLocation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=directional_market_location(5,{{1,2,'E'},{2,2,'N'}}); assert(p.x==2 && p.y==3 && p.votes==2);
}
~~~
{% endraw %}

## 正当性

東西は x のみ、南北は y のみを評価するので最大化は独立。一人の支持する軸範囲は連続区間であり、差分イベントを小さい座標から走査して最初の最大点を選ぶ。

## 計算量・制約

$P$ 人に対し時間 $O(P\log(P+2))$、空間 $O(P+1)$。座標幅には依存しない。
