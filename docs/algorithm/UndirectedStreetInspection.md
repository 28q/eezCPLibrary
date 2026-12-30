---
title: 指定始点終点の全辺巡回最短路（中国人郵便配達問題）
documentation_of: ../../daily/algorithm/UndirectedStreetInspection.hpp
---

## 問題

重み付き無向道路、車庫、終了地点が与えられる。全入力辺を少なくとも1度通って終了地点に着く最小費用と走行辺列を求める。

## API

`undirected_street_inspection(n,edges,depot,finish)` は最小費用と辺番号つきの巡回経路を返す。

自己辺・並行辺・重み0に対応。車庫と終点が同じ場合は閉じた経路。必要な奇偶補正頂点は22以下、道路重み合計は int64_t 以下。条件上限超過を到達不能とは区別する。

## 計算量

$K$ は奇偶補正が必要な頂点数、$N,M$ は頂点・辺数。 時間 $O(K(N+M)\log(M+2)+K2^K+N+M)$、領域 $O(N+M+2^K)$。

## なぜ正しいか

全辺を1回ずつ通る下界をまず置く。始終点を考慮して次数が合わない頂点だけを端とする最小T-joinが、重複して走るべき最小費用を与える。補った多重グラフでEuler路を復元し、車庫から全辺が連結かも実際に確かめる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UndirectedStreetInspection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<TJoinEdge> e{ {0,1,3},{1,2,2}};auto s=undirected_street_inspection(3,e,0,0);
    assert(s && s->cost==10 && s->edges.size()==4);
}
~~~
{% endraw %}
