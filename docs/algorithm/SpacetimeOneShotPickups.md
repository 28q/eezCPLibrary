---
title: 一次元時空の到達可能性を辺とする最大一対一マッチング
documentation_of: ../../daily/algorithm/SpacetimeOneShotPickups.hpp
---

## 問題

直線上の地点と時刻に作業員と荷物の出現イベントが与えられる。一人は出現後に速さ一以下で移動し一件だけ扱える。出現時刻にちょうど引き取れる総件数を最大化する。

## API

`maximum(events)`。`Event{time,position,count,worker}` は同型の作業員または荷物の出現。時刻は非負 32 ビット、座標は符号付き 32 ビット、同時刻同地点での引取りが可能。

## 計算量

イベント数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。人数・荷物数を一件ずつ展開しない。

## なぜ正しいか

座標を $u=t+x, v=t-x$ に変えると、作業員が荷物に間に合う条件はその両座標が荷物以下であること。$u$ 昇順に走査し、各荷物に対して使える $v$ の中で最大の在庫から割り当てる。小さい $v$ の作業員を将来のより小さい上限に残す交換で最適性が保たれる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SpacetimeOneShotPickups.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=SpacetimeOneShotPickups;std::vector<P::Event> e{{0,0,8,true},{3,3,5,false},{1,4,7,false}};
    assert(P::maximum(e)==5);
}
~~~
{% endraw %}
