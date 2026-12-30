---
title: グラフと補グラフで終点以外で非衝突な二歩道の最早到達
documentation_of: ../../daily/algorithm/ComplementaryRoadRailPair.hpp
---

## 問題

全都市間の各組が鉄道か道路の一方でつながる。二人は別々の交通種別で始点から終点へ進み、終点以外の同時滞在を避ける最早完了時間。

## API

`complementary_road_rail_pair(n, rail, s, t)`。自己ループを除く異なる都市の組はすべて鉄道か道路の一方。`optional<RoadRailJourney>` の `.rail`, `.road` に復元した順を格納。終点では待機できる。

## 計算量

$N$ 都市、$M$ 本の鉄道で時間・空間 $O(N+M)$。道路の補集合全体は列挙しない。

## なぜ正しいか

始点と終点の間には必ず片方の直通路がある。その乗り物を一手で終点に着かせれば、もう一方の最短路と途中で衝突しない。よって他方の最短路が答え。補グラフ BFS は未訪問都市のリストを持ち、現在の鉄道隣接を印付けしてそれ以外をまとめて取り除く。走査が失敗した一回は対応する鉄道辺に課金できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ComplementaryRoadRailPair.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=complementary_road_rail_pair(4,{{0,3},{0,2}},0,3);
    assert(r && r->hours==2 && r->rail==std::vector<int>({0,3}));
}
~~~
{% endraw %}
