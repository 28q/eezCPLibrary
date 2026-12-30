---
title: 二連結成分を一辺で接続する指定頂点対距離の最大化
documentation_of: ../../daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp
---

## 問題

互いに分かれた二つの連結無向道路網と各側の指定駅に対し、片側ずつ一駅を選んで道路を一本追加する。指定二駅の最短距離を最大にする接続を求める。

## API

`longest_link_between_disjoint_networks(n,edges,s,t)`。頂点全体は二つの連結成分で、$s,t$ が異なる側に属すること。駅番号は 0 始まり。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

どの始終点間の道も追加辺を越えるので、最短距離は両側の指定駅から接続先までの距離の和 + 1。二側の接続先は独立なので、それぞれの指定駅から最も遠い駅を幅優先探索で選べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LongestLinkBetweenDisjointNetworks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=longest_link_between_disjoint_networks(4,{{0,1},{2,3}},0,3);
    assert(p.length==3 && p.left==1 && p.right==2);
}
~~~
{% endraw %}
