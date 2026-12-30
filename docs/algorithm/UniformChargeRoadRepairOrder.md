---
title: 併合時の資源共有制約を満たす辺追加順序
documentation_of: ../../daily/algorithm/UniformChargeRoadRepairOrder.hpp
---

## 問題

各駅の在庫と単価一定の復旧候補道路がある。つながった区域の在庫を合算し、足りる区域間だけを結び、全駅を結ぶ順序を求める。

## API

`UniformChargeRoadRepairOrder::solve(stock, roads, charge)`。在庫と料金は非負 32 bit、駅と辺は 0 始まり。`optional<vector<int>>` を返す。非連結、または資材不足なら空の optional。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

全域木を任意に取り、下から料金を単独で払える子成分は即座に親へ併合する。払えない子成分との辺は後回し。残った各非根成分は料金未満の在庫しか持たない。全体の在庫が残り料金の総和以上なら、根からそれらを順に接続しても、まだ接続していない成分は全て料金未満なので次の一辺を根側で補える。後回し辺を逆順に処理すればこの親先行順になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformChargeRoadRepairOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::uint32_t> a{0,0,8}; const std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    auto z=UniformChargeRoadRepairOrder::solve(a,e,4);
    assert(z && (*z)[0]==1 && (*z)[1]==0);
}
~~~
{% endraw %}
