---
title: 通路のペアリング変更で全ポータルを往来可能にする最小費用
documentation_of: ../../daily/algorithm/PairedPortalNetworkUpgrades.hpp
---

## 問題

各駅で四ポータルを二対につなぐネットワークに対し、一部の駅で有料の再ペアリングを行い全域を巡回可能にする。

## API

`paired_portal_network_upgrades(stations)`。`FourPortalStation{array<int,4> portal, uint32_t price}`。$N$ 駅で $2N$ 個のポータルを 0 から採番し、各ポータルは異なる二駅に一回ずつ現れる。配列の位置 `(0,1)` と `(2,3)` が対。戻り値の駅では位置 1 と 2 を入れ替える。全体を一周できなければ `nullopt`。

## 計算量

$N$ 駅に対し時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

各ポータルを頂点とし、その両端駅で対になる別ポータルへつなぐと全頂点の次数は 2 で、初期状態は閉路の集まりになる。一駅の二対が異なる閉路に属するとき交差接続に変更すると二閉路を一閉路にできる。支払う駅の集合は初期閉路をつなぐ必要があり、逆に初期閉路上の全域木の各辺を順に切り替えれば必ず未結合の二閉路を統合できる。ゆえに費用順の Kruskal 法で十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PairedPortalNetworkUpgrades.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<FourPortalStation> s{{{0,1,2,3},5},{{0,1,2,3},4}};
    auto r=paired_portal_network_upgrades(s);
    assert(r && r->cost==4 && r->stations==std::vector<int>({1}));
}
~~~
{% endraw %}
