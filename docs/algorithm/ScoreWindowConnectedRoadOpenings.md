---
title: 接頭辞重み和が許容区間内となる連結頂点追加順の数
documentation_of: ../../daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp
---

## 問題

各駅に得点と開設直前の許容得点区間がある。最初の駅は自由で、以降は既開設のどれかに隣接する駅を一つずつ開く。合計が目標となる異なる開設順序数を求める。

## API

`ScoreWindowConnectedRoadOpenings::count(stations,roads,goal)`。`Station{low,high,gain}` は非負。最初の一駅は窓条件を無視し、二駅目以降は既開設集合との隣接が必要。得点が目標に一致した時点で停止する非空順序を数える。$N\le20$、超過時は `length_error`。

## 計算量

時間 $O(N2^N+M)$、空間 $O(2^N+N)$。

## なぜ正しいか

集合内の得点和と外側の隣駅は集合だけで決まる。各一駅を開始順序として一通りずつ置き、現在の得点が窓に入る隣駅へ一つ増やす。順序の最後の駅は一意なので重複しない。得点が 0 の駅もあり得るため、目標に達しても延長可能な別順序を落とさない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ScoreWindowConnectedRoadOpenings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=ScoreWindowConnectedRoadOpenings;
    std::vector<R::Station> s{{0,3,1},{0,3,2}};
    std::vector<std::pair<int,int>> e{{0,1}};
    assert(R::count(s,e,3)==2);
}
~~~
{% endraw %}
