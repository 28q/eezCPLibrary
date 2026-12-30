---
title: 右・下の遷移を通過ごとに反転する第 K 回の出口座標
documentation_of: ../../daily/algorithm/AlternatingWalkExit.hpp
---

各マスに東または南の初期矢印がある。毎回左上から歩き、矢印に従い進んだ直後にその矢印を反転する。盤外に出たら次の回を始める。第 K 回の出口を求める。

## API

`alternating_walk_exit(initial,k)`。1は東、0は南、Kは1以上のuint64。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingWalkExit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=alternating_walk_exit({"1"},2); assert((p==Cell{1,0}));
}
~~~
{% endraw %}

## 正当性

第 K 回の前に各マスを通る合計回数を行優先に伝播する。偶数回なら半々、奇数回なら初期方向が一回多い。通過数の奇偶から第 K 回の矢印が決まるので、その一回だけをなぞる。

## 計算量・制約

時間・空間 $O(HW)$。K の大きさに依存しない。
