---
title: 長さ3の単純路の最大頂点重み和
documentation_of: ../../daily/algorithm/ThreeEdgeJourneyStationScore.hpp
---

## 問題

単純無向道路網と各駅の整数得点が与えられる。四つの異なる駅を三本の道路で順に訪れるとき、合計得点が最大の駅列を求める。

## API

`ThreeEdgeJourneyStationScore::best(weight,roads)` は `optional<Result{score,stops}>` を返す。駅番号は 0 始まり、得点は符号付き 32 bit。自己ループは禁止、同じ道路の重複入力は答えを変えない。

## 計算量

時間 $O(N+M)$、空間 $O(N)$（入力を除く）。

## なぜ正しいか

中央道路 $bc$ を固定する。始点 $a$ を選ぶときは $c$ と終点以外の二駅だけを避ければよい。したがって両端それぞれで得点上位三つの異なる隣駅を保存すれば、最適解が残る。候補を総当たりして四駅の相異性を検査する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeEdgeJourneyStationScore.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> w{-1,5,2,4};
    std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,3}};
    auto r=ThreeEdgeJourneyStationScore::best(w,e);
    assert(r && r->score==10);
}
~~~
{% endraw %}
