---
title: 木の頂点素な星グラフ分割と異なる星の葉間接続制約
documentation_of: ../../daily/algorithm/LeafJoinedStarDepots.hpp
---

## 問題

木の各駅を中心と隣接駅からなる互いに素な星型路線区に分割する。各中心には二葉以上、異なる路線区の連絡辺は葉同士を結び各葉一回までとし、分割可能性と中心・所属を求める。

## API

`solve(parent)` は `optional<Plan>`。根が `-1` の木に対し各駅の所属中心 `owner` と中心一覧 `centers` を返す。各区のレベルは、中心を除く所属駅数。整形式の木で区分けがないときは `nullopt`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

完成した木の葉は連絡辺を持たず、隣は必ず区の中心である。隣接する区の中心間距離は三なので、この葉からの距離が $1\bmod3$ の駅だけが中心になる。各非中心が中心ちょうど一つに隣接し、非中心同士の連絡が各葉高々一つ、各中心の次数が二以上かを確認すれば、この候補が実際の分割であることも保証できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LeafJoinedStarDepots.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1,2,3,4}; auto a=LeafJoinedStarDepots::solve(p);
    assert(a && a->centers.size()==2 && a->owner[2]!=a->owner[3]);
}
~~~
{% endraw %}
