---
title: 頂点ラベルの取得と辺の必要ラベル集合付き有向グラフ最短路
documentation_of: ../../daily/algorithm/KeyDoorCourier.hpp
---

## 問題

各部屋の鍵と各有向通路に必要な色集合が与えられる。鍵を持ち歩きながら配達員が始点から終点へ行く最少移動手順を求める。

## API

`key_door_courier(keys,arcs,colors,source,target,max_states=2000000)` は最少移動の入力通路番号列、または不可能を返す。

キーは物理パズルの色を表すビット集合で、20色以下。部屋の入口で全鍵を取得（始点も含む）。消費や施錠し直しはない。通路には必要な色が全てそろえば入れる。頂点数×色集合数の上限超過は length_error。

## 計算量

$N,M,C$ は部屋数・通路数・色数。 時間 $O(2^C(N+M))$、領域 $O(N2^C+M)$。

## なぜ正しいか

部屋と取得色集合の組だけで今後可能な移動が決まる。各通路で必要色を調べ、到着した部屋の色を和集合にして、単位費用の幅優先探索を行う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/KeyDoorCourier.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> keys{0,1,0};std::vector<KeyDoorArc> e{ {0,1,0},{1,2,1}};
    auto p=key_door_courier(keys,e,1,0,2);assert(p && p->size()==2);
}
~~~
{% endraw %}
