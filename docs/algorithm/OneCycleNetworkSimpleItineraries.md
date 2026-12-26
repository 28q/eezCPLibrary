---
title: 環状線一本を持つ道路網の単純旅程総数
documentation_of: ../../daily/algorithm/OneCycleNetworkSimpleItineraries.hpp
---

## 問題

無向連結道路網に唯一の単純閉路がある。異なる二駅を結ぶ単純路を、逆向きの同じ旅程を一回だけ数えて合計する。

## API

`one_cycle_network_simple_itineraries(n,edges)`。頂点数と辺数が等しい単純・無向・連結グラフを指定する。`branch_size[v]` は周上で、その駅自身と周を使わず届く枝の総駅数。周外では 0。

## 計算量

単純性検査を含め時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

次数 1 の駅を葉から剥がし、その属する最終的な周上駅に個数を集約する。二駅が同じ枝群なら単純路は一本道、異なる枝群なら周を右・左に進む二通り。全対を二通りと仮定して、同じ枝群の対数だけ差し引く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneCycleNetworkSimpleItineraries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=one_cycle_network_simple_itineraries(4,{{0,1},{1,2},{2,0},{2,3}});
    assert(q.total==11 && q.branch_size[2]==2);
}
~~~
{% endraw %}
