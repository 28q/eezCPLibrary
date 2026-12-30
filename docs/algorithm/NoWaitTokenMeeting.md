---
title: 待機不可の複数点の同時合流最早時刻と合流頂点
documentation_of: ../../daily/algorithm/NoWaitTokenMeeting.hpp
---

## 問題


無向グラフと複数の出発頂点が与えられる。各点は各整数時刻に必ず一辺を移動する。 全点が同時に同一頂点に到着できる最早時刻と頂点を返す。不可能なら解なし。

## API

`no_wait_token_meeting(n,edges,starts)` は最短の同時合流時刻・頂点、または不可能を返す。

同じ辺・頂点の共有は許す。自己辺は1歩の待機として機能する。全部同じ始点なら0、駒なしなら時刻0と頂点0。グラフは1頂点以上。

## 計算量

$N,M$ は頂点・辺数、$A$ は駒数、$S$ は異なる出発頂点数。 時間 $O(N+M+A+S(N+M))$、領域 $O(N+M)$。

## なぜ正しいか

同じ頂点へ到達する歩数を偶奇別にBFSする。辺を往復すれば同じ偶奇のまま2歩ずつ延長できるので、全員がその偶奇で到達できる最初の共通時刻は各最短距離の最大。孤立始点が他の場所の駒と合流できない場合を別扱いする。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoWaitTokenMeeting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{ {0,1},{1,2}};std::vector<int> starts{0,2};
    auto s=no_wait_token_meeting(3,e,starts);assert(s && s->vertex==1 && s->rounds==1);
}
~~~
{% endraw %}
