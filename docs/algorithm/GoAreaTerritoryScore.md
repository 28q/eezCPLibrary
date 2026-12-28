---
title: 囲碁の終局盤で石と一色のみが囲む空点を集計する
documentation_of: ../../daily/algorithm/GoAreaTerritoryScore.hpp
---

死石処理の済んだ囲碁盤を与える。各色の石自体と、一色の石だけを境界に持つ空点の四近傍領域を足し、両色の面積得点と中立点を求める。

## API

`go_area_territory_score(board)`。Xは黒、Oは白、.は空点。死活・劫・コミを判定しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GoAreaTerritoryScore.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("X.X"); b.emplace_back("XXX"); auto z=go_area_territory_score(b); assert(z.black==6 && z.neutral==0);
}
~~~
{% endraw %}

## 正当性

同じ空連結成分の点はすべて同一の石境界に面する。探索中に接する色の集合を記録し、一色だけなら全点をその色、どちらも無いか両方なら中立とする。

## 計算量・制約

時間・空間 $O(HW)$。
