---
title: 通過可能頂点・距離制限付き無料遷移回数上限の最短路
documentation_of: ../../daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp
---

## 問題

道路と、無料移動中に通過してよい中間駅が与えられる。通常は道路長を支払い、一回の距離上限以内の無料移動を高々指定回数使えるとき、最小支払距離を求める。

## API

`BoundedFreeRidesThroughAllowedStops::minimum(through,roads,s,t,range,tickets)`。`through[v]` は無料区間の中間駅にできるかを表す 0/1 値。どの駅も無料区間の端点にできる。通常移動は制限なし。`Road{u,v,length}` は無向、長さは `uint32_t`。

## 計算量

$K=\min(\text{tickets},N-1)$ として時間 $O(N^3+KN^2+M)$、空間 $O(N^2)$。

## なぜ正しいか

中間駅を制限した全対最短路が上限内の駅対はパス一枚で結べる。通常の全対最短路も別に求める。前段の到達費用から無料区間一本、さらに有料区間を任意に加えて更新する。すべて非負なので、無料・有料区間の端点列に繰り返しがあればその間を落とせる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BoundedFreeRidesThroughAllowedStops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F=BoundedFreeRidesThroughAllowedStops;
    std::vector<int> allow{0,1,0};
    std::vector<F::Road> r{{0,1,2},{1,2,2}};
    assert(F::minimum(allow,r,0,2,4,1)==0);
}
~~~
{% endraw %}
