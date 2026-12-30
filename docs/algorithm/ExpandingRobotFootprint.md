---
title: 周期的な十字近傍増殖と共通方向移動で占有可能な全セル
documentation_of: ../../daily/algorithm/ExpandingRobotFootprint.hpp
---

岩壁に囲まれた盤で一つの開始点を選び、全機を同じ方向に動かす。移動を一定回数繰り返すたびに各機の四方にも新たな機体が現れる。岩と衝突せずに機体が占めうる全マスを求める。

## API

`expanding_robot_footprint(board, period)`。# は岩、. は床、S は開始候補。周囲は岩で囲む。移動後かつ成長前に止めてもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExpandingRobotFootprint.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(expanding_robot_footprint({"###","#S#","###"},1)[1]=="010");
}
~~~
{% endraw %}

## 正当性

群は中心を持つマンハッタン球である。岩までの距離を d とすると半径は d 未満。中心への早い到着ほど有利なので BFS を1回行う。到着だけ可能で直後の成長に失敗する中心からは次へ進まない。訪問した中心 v の距離 d(v) 未満の各点 p は、中心を p へ最短移動し、p を含んだ時点で停止すればよい。それまでの占有球は v を中心とする安全な球内に収まり、途中の成長でも距離は1ずつしか増えない。最後にそれらの球の和を半径順に広げる。

## 計算量・制約

時間 $O(HW\log(HW))$、空間 $O(HW)$。
