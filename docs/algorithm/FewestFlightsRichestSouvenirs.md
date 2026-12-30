---
title: 最短辺数の中で頂点重み和が最大の全頂点対経路
documentation_of: ../../daily/algorithm/FewestFlightsRichestSouvenirs.hpp
---

## 問題

有向の直行便と都市の価値に対し、任意の二都市間の最少搭乗回数と、その回数内で得られる最大価値を求める。

## API

`FewestFlightsRichestSouvenirs index(value, flights)` を構築し `index.query(from,to)`。価値は非負の `uint64_t` で両端を含む。最短路上の価値和が型に収まらない場合は例外。始終点が同じならその都市だけ。

## 計算量

前処理時間 $O(N(N+M))$、空間 $O(N^2+M)$。問合せ $O(1)$。

## なぜ正しいか

最少搭乗経路は BFS 層が毎回 1 ずつ増えるので、価値を加えても同じ都市の二重取得はない。前の全層を確定した時点で次層に到達する経路の最大価値を記録する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FewestFlightsRichestSouvenirs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    FewestFlightsRichestSouvenirs a({4,9,2,5},{{0,1},{0,2},{1,3},{2,3}});
    auto z=a.query(0,3);assert(z && z->flights==2 && z->value==18);
}
~~~
{% endraw %}
