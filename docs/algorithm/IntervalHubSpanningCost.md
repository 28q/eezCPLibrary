---
title: 区間の全頂点と接続する追加頂点付きグラフの最小全域木
documentation_of: ../../daily/algorithm/IntervalHubSpanningCost.hpp
---

## 問題

並んだ駅と複数の中継駅が与えられる。各中継駅が対応する区間内の全駅へ一定費用で接続できるとき、全駅と全中継駅を結ぶ最小費用を求める。

## API

`minimum(n, hubs)` の `Hub{left,right,price}` は 0 始まり閉区間。各中継駅自身も接続対象。元駅は一駅以上、費用は非負整数。結果は `optional<uint64_t>`。

## 計算量

元駅数 $N$、中継駅数 $Q$ として時間 $O((N+Q)\log(N+Q))$、空間 $O(N+Q)$。

## なぜ正しいか

費用が安い中継駅から Kruskal 法で処理する。既に連結された元駅の成分は連続区間を保つ。新中継駅には最低一本の接続が要り、さらに指定区間の内部に残る成分境界一つごとに一辺必要。それらの境界を集合から消すと各境界は全体を通して一度しか処理しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IntervalHubSpanningCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=IntervalHubSpanningCost;std::vector<P::Hub> h{{0,1,5},{1,2,2}};
    assert(P::minimum(3,h)==14);
}
~~~
{% endraw %}
