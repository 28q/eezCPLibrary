---
title: 下向き単調移動と水平移動方向反転費用付き最大重み経路
documentation_of: ../../daily/algorithm/DescendingStopsWithTurnEnergy.hpp
---

## 問題

疎な平面上の報酬地点と向き替え費用が与えられる。上昇はできず、水平移動は現在の向きのみ。右向きで左上から出発し、各報酬を一度だけ得る行程の最大純益を求める。

## API

`DescendingStopsWithTurnEnergy::maximum(stops,turn_cost)` は `int64_t`。`Stop{x,y,gain}` の座標と報酬、旋回費用は `uint32_t`。開始は $x=0$、すべての点より上、右向き。途中の純益が負でも移動を続けられる。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

同高度で逆向きへの折返しが必要なら、無料の横移動を端まで延長してから反転できる。このため各高度の得点は左右どちらか一方の掃引で回収し、旋回は高度間にまとめられる。上の点から同じ向きで到達できる最高得点は、横座標の前方・後方最大値で得る。行の二方向を独立に処理してから次の高度へ反映する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DescendingStopsWithTurnEnergy.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using B=DescendingStopsWithTurnEnergy;
    std::vector<B::Stop> p{{1,2,5},{3,2,5},{1,1,8}};
    assert(B::maximum(p,3)==15);
}
~~~
{% endraw %}
