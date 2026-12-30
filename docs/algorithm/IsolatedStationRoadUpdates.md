---
title: 辺追加・指定頂点の全接続辺削除後の孤立頂点数
documentation_of: ../../daily/algorithm/IsolatedStationRoadUpdates.hpp
---

## 問題

道路を一本加える操作と、一駅に接続する全道路を撤去する操作の各直後について孤立駅数を求める。

## API

`IsolatedStationRoadUpdates(n)` は空の無向グラフ。`add(u,v)` と `isolate(v)` は更新後の孤立数、`isolated()` は現在数を返す。既設辺の再追加は何もしない。

## 計算量

追加 $O(\log N)$、撤去 $O((d+1)\log N)$。撤去する道路は一度の追加につき一度しか消えず、$Q$ 操作で合計 $O(N+Q\log N)$。空間 $O(N+M)$。

## なぜ正しいか

孤立かどうかが変わるのは次数が 0 と 1 の間で変わったときだけ。対向する駅の隣接集合から道路を取り除いて、その直後に空になった駅と撤去した駅の分を数え直す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IsolatedStationRoadUpdates.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    IsolatedStationRoadUpdates g(3);
    assert(g.add(0,1)==1 && g.add(1,2)==0 && g.isolate(1)==3);
}
~~~
{% endraw %}
