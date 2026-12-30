---
title: 長方形禁止領域付きの右下ランダムウォーク到達確率
documentation_of: ../../daily/algorithm/RectangularHoleSurvival.hpp
---

右か下に等確率で進み、外周で一方しか選べなければ必ずその方向に進むロボットに対し、欠落した長方形を避けて左上から右下へ到達する確率を求める。

## API

`rectangular_hole_survival(h,w,top_left,bottom_right)`。穴は両端を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangularHoleSurvival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=rectangular_hole_survival(3,3,{1,1},{1,1}); assert(p>0.499999L && p<0.500001L);
}
~~~
{% endraw %}

## 正当性

生存経路は穴の上を通って右辺を越えるか、左を通って下辺を越えるかのどちらか一方。その一歩の直前までは右端・下端に触れないので、到達確率は二項係数と2の累乗で表せる。出発点か終点が穴なら成功確率は0。

## 計算量・制約

時間 $O(H+W)$、追加空間 $O(1)$。各辺は公式制約と同じ $10^5$ 以下。
