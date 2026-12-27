---
title: 長方形の縁を反時計回りに進むロボットの位置と到着方向を得る
documentation_of: ../../daily/algorithm/PerimeterCommandRobot.hpp
---

左下から東を向いて進み、次の一歩で外に出るときだけ左へ90度曲がる。複数の大量歩行命令の後の位置と向きを求める。

## API

`PerimeterCommandRobot(w,h)`、`step(uint64_t)`、`pose()`。幅・高さ2以上、yは上向き。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PerimeterCommandRobot.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    PerimeterCommandRobot b(3,2); b.step(6); auto p=b.pose(); assert(p.x==0 && p.y==0 && p.direction=="South");
}
~~~
{% endraw %}

## 正当性

外周の格子点位置を周長で割った剰余に対応させる。角では次に出る方向でなく最後に入った辺の向きを返す。開始前だけは東向きという例外があるため、一度でも動いたかを保持する。

## 計算量・制約

各命令・照会とも時間 $O(1)$、空間 $O(1)$。
