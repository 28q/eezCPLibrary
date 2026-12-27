---
title: 迂回道路の開閉後も元の木を深さ優先で得られる起点数
documentation_of: ../../daily/algorithm/ToggleDetourDfsRootCounts.hpp
---

## 問題

木の道路は常に残り、それ以外の無向道路が開閉する。毎回、隣接順を適切に選んだ深さ優先探索が元の木を探索木として得るような起点の個数を求める。

## API

`toggle_detour_dfs_root_counts(parent,toggles)`。木の辺以外の二駅対だけを開閉し、多重道路は作らない。初期の追加道路は 0 本。始点候補には全駅を含む。

## 計算量

時間 $O((N+Q)\log N)$、空間 $O(N+Q)$。

## なぜ正しいか

無向 DFS 木において、木にない辺は必ず祖先子孫を結ぶ。逆に全追加辺がこの形なら、各頂点で木の子への辺を先に調べる順により元の木を得る。道路の両端から見て相手と逆側の枝に根があれば祖先子孫になり、それ以外の根が禁止される。禁止集合は DFS 順で高々 3 区間なので、区間の被覆数を加減し、0 の個数を維持する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ToggleDetourDfsRootCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=toggle_detour_dfs_root_counts({-1,0,0},{{1,2},{2,1}});
    assert((q==std::vector<int>{2,3}));
}
~~~
{% endraw %}
