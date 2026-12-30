---
title: 訪問済み頂点の係数で辺重みを乗算できる最短路
documentation_of: ../../daily/algorithm/BicycleSwitchRoute.hpp
---

## 問題

道路の長さと各街の自転車の遅さが与えられる。訪問済みの街で乗り換え、目的地までの総移動時間を最小化する。

## API

`bicycle_switch_route(roads,slow,start,goal,budget=5000000)` は最短時間、経路なしなら `nullopt`を返す。

移動時間は長さ×乗車中の遅さ。乗換無料で遅さ0も可。状態予算超過・64ビット超過は例外。

## 計算量

N は都市数、M は道路数、K は異なる乗数の個数。 時間 $O((N+M)K\log(NK+M K+2))$、領域 $O((N+M)K)$。

## なぜ正しいか

小さい乗数は常に有利なので今までの最小値だけを保てばよい。街と乗数順位を組にした非負辺グラフで最短路を求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BicycleSwitchRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<BicycleRoad>> g(2); g[0].push_back({1,4}); assert(bicycle_switch_route(g,std::vector<std::uint32_t>{3,1},0,1)==12);
}
~~~
{% endraw %}
