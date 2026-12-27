---
title: 駅を順に閉鎖した際の全駅対最短距離の総和
documentation_of: ../../daily/algorithm/StationRetirementDistanceTotals.hpp
---

## 問題

完全有向路線の費用と全駅の閉鎖順が与えられる。各駅を閉じる直前、残る駅のみを経由した全順序付き駅対の最短距離総和を求める。

## API

`totals(cost, retirement)`。非負 32 ビットの完全有向費用行列は対角 0、閉鎖順は駅番号の順列。`uint64_t` の合計を返し、合計が収まらない場合は `overflow_error`。

## 計算量

時間 $O(N^3)$、空間 $O(N^2)$。

## なぜ正しいか

閉鎖を逆順にして中継可能駅を一つずつ開く。新駅 $v$ を経由しない最短路は前のまま、経由する最短路は $i\to v$ と $v\to j$ の二つに分けられる。未開駅を端点とする成分も更新しておけば、次の開通で必要な距離が既にそろう。集計する端点だけをその時点の開駅に限る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StationRetirementDistanceTotals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> c{{0,5},{4,0}};std::vector<int> o{0,1};
    auto a=StationRetirementDistanceTotals::totals(c,o);assert(a[0]==9 && a[1]==0);
}
~~~
{% endraw %}
