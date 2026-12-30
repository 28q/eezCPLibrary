---
title: 右・下の機能グラフの一点反転と出口重みの全始点総和
documentation_of: ../../daily/algorithm/RoutedBorderHerd.hpp
---

各マスに1頭ずついる長方形の盤で、全員が各マスの東・南の標識に従い、出口別の料金を払う。一点の標識を反転するたびに全員の合計料金を求める。

## API

`RoutedBorderHerd(arrows, right, bottom)`、`total()`、`flip(Cell)`。標識は R/D。料金は非負の int32。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RoutedBorderHerd.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    RoutedBorderHerd h({"R"},{2},{7}); assert(h.total()==2 && h.flip({0,0})==7);
}
~~~
{% endraw %}

## 正当性

行順・列順の流量累積で各点の通過頭数が決まる。反転点の頭数を旧経路から引き新経路に加えると、出口別頭数の変化が料金に反映される。

## 計算量・制約

構築 $O(HW)$、更新 $O(H+W)$、合計取得 $O(1)$、空間 $O(HW)$。
