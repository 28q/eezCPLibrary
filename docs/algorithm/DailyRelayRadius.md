---
title: 日別距離閾値で反復する多始点グラフ到達の初回時刻
documentation_of: ../../daily/algorithm/DailyRelayRadius.hpp
---

## 問題

辺に非負の長さを持つ無向交通網と初期拠点が与えられる。各日の開始時の全拠点から、その日の予算距離以内の頂点を次の拠点に加える。各頂点が初めて拠点になる日を求める。

## API

`daily_relay_radius(n,roads,seeds,budgets)`。辺は `{u,v,length}`、予算・長さは非負32ビット整数。初期拠点は0日目、未到達は −1。同じ日に新しく到達した地点では予算がリセットされない。

## 計算量

頂点数 $N$、辺数 $M$、日数 $D$ に対し $O(N+D+M\log M)$ 時間、$O(N+M)$ 補助領域。

## なぜ正しいか

翌日の候補には既存拠点からの1辺目の長さだけを保存し、その日の予算以下を取り出す。当日は、残り行程を距離順に処理して初到達日を確定する。新拠点からの辺は当日分には消費距離を加えて、翌日用には辺の長さだけで登録する。各辺は定数回しか登録しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DailyRelayRadius.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<DailyRelayRoad> a{{0,1,2},{1,2,2}};
    assert(daily_relay_radius(3,a,std::vector<int>{0},std::vector<unsigned>{3,2})==std::vector<int>({0,1,2}));
}
~~~
{% endraw %}
