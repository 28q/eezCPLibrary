---
title: 一部の駅色を固定した木の隣接異色彩色数
documentation_of: ../../daily/algorithm/ListedThreeColorTreeStations.hpp
---

## 問題

木と各駅の色候補が与えられる。三色で各駅を塗り、隣接駅の色が必ず異なる塗り方の数を求める。

## API

`count(parent, masks, mod)`。駅の色 $c\in\{0,1,2\}$ を選んでよいことを `masks[v]` のビット $c$ で表す。0 は不可能、7 は三色自由。法は正で既定値 $10^9+7$。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

部分木根を色 $c$ に固定した塗り方の数を持つ。子の根では $c$ 以外の二色の数を足して選べ、子部分木は独立。これらの積を許可色ごとに計算し、最後に根の三色を合計する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ListedThreeColorTreeStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0},m{7,1,2};assert(ListedThreeColorTreeStations::count(p,m)==1);
}
~~~
{% endraw %}
