---
title: 木の駅を二歩以内のジャンプで一巡する
documentation_of: ../../daily/algorithm/CyclicTwoHopTreeTour.hpp
---

## 問題

木の全駅を一回ずつ訪れて戻る。隣り合う訪問駅間が木の距離2以内である巡回順を求める。

## API

`tour(parent)`。閉路の最初は末尾に繰り返さない。1、2 駅も扱う。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

葉を一度除いた芯に三分岐があると、分岐点を巡回順から抜いた一本の道は、三側の奥にそれぞれ端点を必要とし不可能。芯が道なら芯の頂点を交互に往路・復路へ置き、その葉を反対側の列へ並べると隣接する訪問地点の距離は2以下になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CyclicTwoHopTreeTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=CyclicTwoHopTreeTour::tour({-1,0,1,2,2});
    assert(r && r->size()==5);
}
~~~
{% endraw %}
