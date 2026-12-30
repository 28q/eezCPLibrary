---
title: 二本の根付き木の鎖と反鎖を同時に満たす最大頂点集合
documentation_of: ../../daily/algorithm/TwoTreeChainAntichainStations.hpp
---

## 問題

駅集合を共有する二つの根付き木がある。選んだ駅が一方では一本道上の祖先子孫、他方ではどの二駅も祖先子孫でないときの最大個数と駅集合を求める。

## API

`two_tree_chain_antichain_stations(chain_parent,apart_parent)`。両木は同じ番号集合で、根の番号は互いに異なってよい。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

第一の木の根道を DFS で動かす。道上の駅を第二の木の部分木区間に変換すると、区間は包含か互いに素のどちらかである。包含極小区間は全て互いに素で、他の互いに素な選択から単射できるため最大反鎖となる。新しい区間に既存の極小区間が含まれれば無視し、既存の極小区間に含まれればそれ一つを置換する。帰りに戻して各根道を調べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoTreeChainAntichainStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=two_tree_chain_antichain_stations({-1,0,1,2},{-1,0,0,0});
    assert(q.size()==3);
}
~~~
{% endraw %}
