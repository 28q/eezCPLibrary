---
title: 上昇と下降の辺評価が異なるグラフで最大得点の終点を選択
documentation_of: ../../daily/algorithm/DownhillEnjoymentTrip.hpp
---

## 問題

任意地点で終了可能。下りは標高差だけ得、上りはその倍失う移動の最大得点。

## API

`best_downhill_trip(height,roads,start)` は `(最大満足度, 最小番号の最適終了点)`。標高は `int32_t`、道は無向、移動しなくてもよい。

## 計算量

時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

経路上の獲得点は始点と終点の標高差から上り区間の標高差の総和を引いたものである。後者の各辺寄与は非負なので、通常の最短路で各終点の最適値を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DownhillEnjoymentTrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>h{10,12,0};std::vector<std::pair<int,int>>e{{0,1},{1,2}};
    assert(best_downhill_trip(h,e,0).first==8);
}
~~~
{% endraw %}
