---
title: 木の各頂点に対する距離が周期の倍数となる異枝の終点対数
documentation_of: ../../daily/algorithm/BranchDivisibleServerPairs.hpp
---

## 問題

正の距離付き木に対し、各中継駅からの距離がともに周期の倍数で、同じ最初の辺を使わない終点対の個数を求める。

## API

`branch_divisible_server_pairs(parent, length, period)`。根の辺長ダミーは 0、他の辺長と周期は正の `uint32_t`。

## 計算量

時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

中継駅から隣の辺を一つ固定すると、その先側の頂点は一つの枝をなす。距離の剰余を DFS で渡し、0 の頂点を枝別に数える。異なる枝にある終点の対だけが辺を共有しないので、既処理の個数との積を足せば各対が一度だけ数えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BranchDivisibleServerPairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((branch_divisible_server_pairs({-1,0,1},{0,2,4},2)==std::vector<std::uint64_t>{0,1,0}));
}
~~~
{% endraw %}
