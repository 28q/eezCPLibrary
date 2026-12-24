---
title: 配達を中継せず1ラウンドで在庫を合わせる
documentation_of: ../../daily/algorithm/SingleRoundStockDelivery.hpp
---

## 問題

頂点ごとの初期在庫 $P$、目標 $Q$、容量つきの有向路線が与えられる。各荷物を留めるか1辺だけ運び、1ラウンドで $Q$ を作れるか求める。

## API

`single_round_stock_delivery(p,q,arcs)` は可否・各入力辺で運ぶ個数を返す。

各路線は (from,to,capacity)。到着直後の荷物を同じラウンドに再出荷することはできない。在庫と容量は uint32_t。並行辺、自己辺も可。

## 計算量

$V=2N+2$、$E=O(N+M)$ は分割後のフローグラフの頂点・辺数。 時間 $O(V^2E)$、領域 $O(V+E)$。

## なぜ正しいか

始点側と終点側に頂点を複製する。各元在庫から行先への容量制約、同じ場所に留める選択、各目標個数を流量で表現する。全在庫が流れたときに限り実現でき、整数流をそのまま各辺の出荷数にできる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleRoundStockDelivery.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{2,0}, q{0,2};
    std::vector<StockShippingArc> e{ {0,1,2}};
    auto a=single_round_stock_delivery(p,q,e);assert(a && (*a)[0]==2);
}
~~~
{% endraw %}
