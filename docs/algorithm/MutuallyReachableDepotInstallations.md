---
title: 相互到達できる駅を覆う最小費用の拠点配置と場合の数
documentation_of: ../../daily/algorithm/MutuallyReachableDepotInstallations.hpp
---

## 問題

有向網と各駅の拠点設置費が与えられる。全駅が少なくとも一つの拠点と相互到達可能なように配置する。設置数を最小にした上で総費用を最小化し、最適配置数も求める。

## API

`minimum(cost, arcs, mod)` に各駅の非負設置費と 0 始まり有向辺を渡す。`{depots,total,ways}` を返す。法は正で既定 $10^9+7$。同額の別の駅は別配置。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

相互到達可能性で分けた一つの強連結成分内は一拠点で覆えるが、別成分は覆えない。したがって各成分から一駅ずつ必要。費用最小の駅を選ぶ方法の数は成分ごとの候補数の積である。費用ゼロの駅があっても不要な追加拠点は数えない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MutuallyReachableDepotInstallations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=MutuallyReachableDepotInstallations;std::vector<std::uint32_t> c{2,2,5};std::vector<P::Arc> e{{0,1},{1,0}};
    auto a=P::minimum(c,e);assert(a.total==7 && a.depots==2 && a.ways==2);
}
~~~
{% endraw %}
