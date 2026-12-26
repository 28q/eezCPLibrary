---
title: 全都市への最短距離を変えず取り止められる首都特急の最大集合
documentation_of: ../../daily/algorithm/RedundantCapitalExpressTrains.hpp
---

## 問題

通常の無向道路と首都発の特急候補がある。各都市への最短距離を保存したまま廃止可能な最多の特急IDを返す。

## API

`redundant_capital_express_trains(n, roads, trains, capital)`。一般道は `ExpressRoad{a,b,weight}`、**正**の重みの無向辺。首都からの特急 `(行先,料金)` は非負、同じ都市への複数便を許す。戻り値は廃止 ID（0 始まり、入力順）。

## 計算量

$M$ 道路、$K$ 特急に対して時間 $O(N+(M+K)\log(N+M+K))$、空間 $O(N+M+K)$。

## なぜ正しいか

特急だけでの距離を初期値に道路 Dijkstra を行う。より近い都市から通常の道路で最短距離を実現できる都市は特急不要。通常道路は正なので、この根拠を逆にたどると必ず距離が減って首都か特急必須都市に着く。それ以外の到達可能な非首都には同額最短の特急が少なくとも一本必要であり、その一本だけ残せば全距離を保つ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RedundantCapitalExpressTrains.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=redundant_capital_express_trains(3,{{1,2,2}},{{1,3},{2,5},{1,3}},0);
    assert((a==std::vector<int>{1,2}));
}
~~~
{% endraw %}
