---
title: 首都発のどこへの旅でも未改修道路を一本までにする整備案数
documentation_of: ../../daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp
---

## 問題

木の道路の一部を改修する。各候補首都について、首都から全駅への道に未改修道路が高々一本だけ含まれる改修集合の数を求める。

## API

`one_unrepaired_road_capital_plans(parent,mod)`。入力の根は木の表現に使うのみ。法は正の 32 bit、合成数でもよい。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

首都から改修済み道路だけで届く区域を取ると、境界道路だけが未改修で、その向こうの全道路は改修済みでなければならない。よって整備案は首都を含む連結頂点集合と一対一。各隣接枝について「入れない 1 通り + その枝の入口を含む通り数」を掛ける。前後積で特定一枝を除くので法による除算は不要。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((one_unrepaired_road_capital_plans({-1,0,1},10)==std::vector<std::uint32_t>{3,4,3}));
}
~~~
{% endraw %}
