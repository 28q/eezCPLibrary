---
title: √N 個以上の独立集合または長さ√N以上の単純閉路構成
documentation_of: ../../daily/algorithm/LongCycleOrIndependentStations.hpp
---

## 問題

単純連結無向グラフで、頂点数の平方根切上げ個の独立頂点か、それ以上の長さの単純閉路を求める。

## API

`find(n,edges)`。$N\ge5$ の単純連結無向グラフ。`Result{cycle,vertices}` のフラグが真なら閉路、偽なら独立集合。

## 計算量

重複辺検査を含め時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

DFS の非木辺は祖先・子孫を結ぶ。深さの差が $K-1$ 以上なら必要長の閉路が作れる。なければ帰りがけ順の頂点を選び、その隣を除く。残る隣は距離 $K-2$ 以内の祖先だけなので、一回の選択で消えるのは高々 $K-1$ 点。$N>(K-1)^2$ なので $K$ 点を選べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LongCycleOrIndependentStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=LongCycleOrIndependentStations::find(5,{{0,1},{0,2},{0,3},{0,4}});
    assert(!r.cycle && r.vertices.size()==3);
}
~~~
{% endraw %}
