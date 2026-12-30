---
title: 単一辺色のみで各頂点対が連結となる色の個数
documentation_of: ../../daily/algorithm/SingleCompanyConnectivityCounts.hpp
---

## 問題

各道路に会社の番号が付いた無向網と駅対のクエリが与えられる。各駅対について、一社の道路だけを使って到達できる会社の数を求める。

## API

`count(n, roads, queries)` の各 `Road{a,b,company}` の会社ラベルは任意の整数。クエリは相異なる二駅の組。重複照会や同じ会社の多重辺を許す。

## 計算量

道路数 $M$、照会数 $Q$ として時間 $O((M+Q)\sqrt M\log(M+Q))$（$M\ge2$、$M<2$ なら $O(Q\log Q+1)$）、空間 $O(M+Q)$。

## なぜ正しいか

会社ごとに専用の DSU を作る。道路数が少ない会社は成分内の駅対を列挙して、実際に照会された対だけを加点する。多い会社は逆に照会を一巡して同成分を判定する。境界を平方根に置くと小成分の対列挙と大会社の照会走査がともに抑えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleCompanyConnectivityCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=SingleCompanyConnectivityCounts;std::vector<P::Road>e{{0,1,3},{1,2,3},{0,2,7}};std::vector<P::Pair>q{{0,2},{1,2}};
    auto r=P::count(3,e,q);assert(r[0]==2 && r[1]==1);
}
~~~
{% endraw %}
