---
title: オンラインの地点追加と最短距離の全成分同時結合
documentation_of: ../../daily/algorithm/IncrementalClosestCityGroupMerges.hpp
---

## 問題

座標点を逐次追加する。異成分間のマンハッタン距離の最小値を求め、同率の全組を一度に結合する操作と連結照会を行う。

## API

`IncrementalClosestCityGroupMerges(capacity)` は最終地点数の上限を取る。`add(x,y)` は新番号、`join_nearest()` は現時点の最短の全異成分ペアを一括結合し距離を返す。成分が一つ以下なら `nullopt`。`same(u,v)` は現時点の連結性。

## 計算量

全 $N$ 地点の追加・結合の合計時間 $O(N^2\log N)$、空間 $O(N^2)$。空の結合照会と所属照会も別に各 $O(1)$、$O(\alpha(N))$。

## なぜ正しいか

新点から既存点への全距離をヒープに登録する。既に同成分の辺を捨て、最初の有効距離に等しい候補を全てまとめて結ぶ。必要な同率結合を逃さず、各ペアが取り出されるのは一度だけ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IncrementalClosestCityGroupMerges.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    IncrementalClosestCityGroupMerges a(4);
    a.add(0,0); a.add(1,0); a.add(2,0);
    assert(a.join_nearest()==1 && a.same(0,2));
}
~~~
{% endraw %}
