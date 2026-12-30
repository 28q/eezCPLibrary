---
title: 任意回の辺通過を許す歩道辺重みのビットAND最小化
documentation_of: ../../daily/algorithm/RepeatableRoadBitAndFares.hpp
---

## 問題

非負のビット運賃を持つ無向道路網で、何度でも辺を辿れる。移動で使った全運賃の AND を最小化する全端点対問い合わせに答える。

## API

`RepeatableRoadBitAndFares(n, roads)`。`BitAndFareRoad{u,v,uint32_t fare}` を渡し `query(a,b)`。同じ駅なら空の移動の費用 0 を返す規約。

## 計算量

構築時間 $O((N+M)\alpha(N))$、空間 $O(N)$。クエリ $O(1)$。

## なぜ正しいか

異なる二頂点が同じ成分なら、成分の全道路を寄り道で通ってから目的地に着ける。使用辺を増やすほど AND は増えないので、成分全体の AND が達成可能な下限である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RepeatableRoadBitAndFares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    RepeatableRoadBitAndFares a(3,{{0,1,7},{0,2,4}});
    assert(a.query(0,1)==4);
}
~~~
{% endraw %}
