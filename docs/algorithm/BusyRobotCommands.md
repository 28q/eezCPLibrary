---
title: 停止時のみ新目的地を受理する時刻付き命令列の通過判定
documentation_of: ../../daily/algorithm/BusyRobotCommands.hpp
---

## 問題

時刻と目的座標の命令列に対し、ロボットは停止中に限り新しい目的地へ単位速度で走り始める。各命令の座標を次の命令までに通ったか求める。

## API

`busy_robot_commands(time,target,origin=0)` は元の命令順の達成可否列を返す。

時刻は厳密昇順。次の命令時刻ちょうどの通過も成功で、最後の命令には期限がない。無視された命令も通過すれば成功。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(N)$。

## なぜ正しいか

採用済み目的地と出発時刻から任意のイベント時刻の位置が直接計算できる。連続するイベント間では単調に移動するので、両端の間に命令座標があることが達成と同値。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BusyRobotCommands.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=busy_robot_commands(std::vector<std::uint64_t>{1,2},std::vector<int>{4,2}); assert(!a[0] && a[1]);
}
~~~
{% endraw %}
