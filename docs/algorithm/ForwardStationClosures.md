---
title: 前向き交通網で各駅を閉鎖したときの最少移動回数
documentation_of: ../../daily/algorithm/ForwardStationClosures.hpp
---

## 問題

番号の増える方向のみに移動できる交通網が与えられる。各駅を1つずつ閉鎖した場合の、駅0から終点までの最少移動回数をすべて求める。

対応する競技問題: [ABC291F](https://atcoder.jp/contests/abc291/tasks/abc291_f)。

## API

`forward_station_closures(n,roads)` は長さ $N$ の結果を返す。辺は0始まり `(from,to)` で `from<to`。各要素は最短辺数または −1。始点・終点を閉鎖する場合も −1。$N\ge1$。

## 計算量

$O(N+M\log M)$ 時間、$O(N+M)$ 領域。辺長幅に制限はない。

## なぜ正しいか

駅 $k$ を通らない経路は必ず1本の辺 $u<k<v$ を通る。この辺の前後はそれぞれ $k$ より前、後にしかないため、閉鎖前の始点距離・終点距離をそのまま使える。閉鎖駅を右に掃引し、辺の担当開区間が現在駅を含む候補の最小値をヒープで取得する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ForwardStationClosures.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> a{{0,1},{1,3},{0,2},{2,3}};
    assert(forward_station_closures(4,a)==std::vector<int>({-1,2,2,-1}));
}
~~~
{% endraw %}
