---
title: 時間に依存する通過条件と移動費用を持つ格子の最短到着時刻
documentation_of: ../../daily/algorithm/RecedingCavePaddling.hpp
---

床高と天井高を持つ格子洞窟で、初期水位から毎0.1秒に1 cm水位が下がる。通行に必要な高さ50 cmと、出発床上の水深20 cmによる1秒/10秒の速度差を満たす最短到着時間を求める。

## API

`receding_cave_paddling(initial,ceiling,floor)`。左上から右下、初期のままで通れる辺は水位低下前に何本でも時間0で通る。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RecedingCavePaddling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=receding_cave_paddling(100,{{150,140}},{{0,0}}); assert(t && *t==20);
}
~~~
{% endraw %}

## 正当性

隣接室間で両床と両天井の固定の高さ条件を検査する。最早出発時刻は現在時刻と、到着室の天井下50 cmまで水が引く時刻の最大。後に出ても水深が減って速くはならないので、この時刻だけを用いる Dijkstra 法が正しい。

## 計算量・制約

時間 $O(HW\log(HW))$、空間 $O(HW)$。水位・床・天井は非負の32ビット整数。
