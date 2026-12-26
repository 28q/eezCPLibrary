---
title: 最少回数で木全体を踏破し各回限定の薬を最多回収する
documentation_of: ../../daily/algorithm/MinimumTraversalPotionRoute.hpp
---

## 問題

各回は根から任意の末端まで進み、指定都市にその回だけ現れる薬を拾える。木を最少回数で覆い、その中で回収量を最大化。

## API

`minimum_traversal_potion_route(parent, spawn)` は `PotionRouteResult{traversals,collected}` を返す。各回、一つの薬が指定頂点に現れ、その回の経路上にあれば拾える。各葉へ最低 1 回訪れる。薬の列は最少回数以上必要で、それ以降の薬は使わない。根のみでも一回訪れる。

## 計算量

$N$ 頂点、薬の列長 $P$ に対して時間 $O(N+P)$、空間 $O(N)$。

## なぜ正しいか

一回で到達できる葉は一つなので、最少回数は葉数。最少回数での計画は各葉への一回ずつの割当てであり、指定時刻の薬を拾うにはその頂点の子孫にある未使用の葉と対応付ければよい。下から子孫側の薬を先に割り当て、残る葉を現在頂点の薬に使う。祖先の薬はより広い候補を持つので、これで割当ての最大個数を失わない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumTraversalPotionRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=minimum_traversal_potion_route({-1,0,0},{1,1,2});
    assert(r.traversals==2 && r.collected==1);
}
~~~
{% endraw %}
