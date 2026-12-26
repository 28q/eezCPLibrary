---
title: 二種類の削除費用で必要な空き容量を確保する
documentation_of: ../../daily/algorithm/TwoTariffEviction.hpp
---

各アプリに解放容量と削除費用 1 または 2 が与えられる。一度削除したアプリを重ねて選べない。 合計で少なくとも $T$ を解放する削除費用の最小値を求める。

## API

`minimum_two_tariff_eviction(items, target)`。各 `EvictionItem` は `{容量, 費用}`。不可能なら `nullopt`、目標 0 は費用 0。費用が 1/2 以外なら `invalid_argument`。項目数・各容量は32ビット範囲。

~~~cpp
#include "daily/algorithm/TwoTariffEviction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<EvictionItem> apps{ {6,2}, {4,1}, {3,1} };
    assert(minimum_two_tariff_eviction(apps,7)==2);
}
~~~

## 正当性と計算量

費用別の採用個数が決まれば、各種類から容量の大きい順に取るのが最良。費用 2 の採用個数をすべて試す。費用 1 で追加すべき個数は、降順容量の累積和の二分探索で最小にできる。

項目数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
