---
title: 指定頂点部分集合内の距離和最小の頂点（グラフメディアン）
documentation_of: ../../daily/algorithm/TransitTransferStationMedian.hpp
---

## 問題

順に並んだ駅番号で複数の路線が与えられる。二路線以上が通る乗換駅の中から、他の全乗換駅までの最短の駅間移動回数の和が最小の駅を求める。

## API

`best(n, lines)`。駅は 0 始まり。各路線は停車順の駅番号列で、隣り合う駅間を双方向に移動できる。二路線以上に現れる重要駅同士が全て到達可能なら `Result{station,sum}`、候補なし・到達不能なら `nullopt`。同率は小さい駅番号。

## 計算量

停車駅の延べ数 $S$、重要駅数 $H$ に対し時間 $O((H+1)(N+S))$、空間 $O(N+S)$。

## なぜ正しいか

路線間の重複は路線番号ごと一度だけ数える。重要駅を始点にした幅優先探索で、途中に普通駅を挟んでも正しい最短距離を得る。重要駅に限った距離の総和で比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TransitTransferStationMedian.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using T=TransitTransferStationMedian;
    auto r=T::best(4,{{0,2,1},{1,3,0}});
    assert(r && r->station==0 && r->sum==2);
}
~~~
{% endraw %}
