---
title: 予算と辺別減額単価のある最小全域木の費用最小化
documentation_of: ../../daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp
---

## 問題

各候補道路の基本費と一単位値下げに必要な予算、全予算が与えられる。基本費は負まで下げられる。全駅を結ぶ木を選んだ後の最少総費用と値下げ対象を求める。

## API

`minimum(n, edges, budget)`。各 `Road{u,v,price,unit}` は符号付き 32 ビット基本費と正の 32 ビット削減単価。予算は非負 32 ビット。`Plan` は選んだ辺 ID と、値下げする辺 `discounted`・値下げ幅 `amount` を持つ。非連結なら `nullopt`。

## 計算量

時間 $O(M\log M+(N+M)\log N)$、空間 $O(M+N\log N)$。

## なぜ正しいか

木を固定すると単価が一番安い辺に予算を集中してよい。よって値下げ先 $e$ を全て試し、$e$ を必須とした最安木から削減額を引いて比較する。基本費の最小全域木で $e$ の両端間の最重辺を入れ替えると $e$ 必須の最安木になる。最大辺は二分持ち上げで照会できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UnitUpgradeSpanningRoadNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=UnitUpgradeSpanningRoadNetwork;std::vector<P::Road>e{{0,1,4,10},{1,2,4,10},{0,2,7,1}};
    auto a=P::minimum(3,e,10);assert(a && a->total==1 && a->discounted==2);
}
~~~
{% endraw %}
