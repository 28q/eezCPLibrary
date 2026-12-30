---
title: 同一の平面移動・旋回命令列の無限反復軌跡の有界性・外接矩形
documentation_of: ../../daily/algorithm/RepeatingRobotFootprint.hpp
---

## 問題

ロボットが原点から北向きで出発し、前進・左折・右折の指令列を無限に反復する。訪問位置が有界か判定し、有界なら全訪問点の最小軸平行矩形を求める。

## API

`repeating_robot_footprint(commands)` の各文字は `G`（1歩前進）、`L`、`R`。東を $+x$、北を $+y$ とする。`{xmin,xmax,ymin,ymax}` を返し、非有界なら `nullopt`。空の指令列の矩形は原点のみ。長さは `INT_MAX` 以下。

## 計算量

時間 $O(N)$、補助領域 $O(1)$。

## なぜ正しいか

1周期後に向きが同じなら反復ごとに同一の変位が加わる。変位が非零の場合だけ無限遠へ進む。向きが変わるなら1周期の変位を90度単位で回転して足すことになり、4周期以内に向きと位置が元どおりになる。戻るまでに実際に訪れた座標の最小・最大が全反復の範囲である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RepeatingRobotFootprint.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto b=repeating_robot_footprint("GL");
    assert(b && b->xmin==-1 && b->ymax==1);
    assert(!repeating_robot_footprint("GG"));
}
~~~
{% endraw %}
