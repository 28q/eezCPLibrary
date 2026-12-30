---
title: K 要素以下の選択で総和と最小値の積を最大化
documentation_of: ../../daily/algorithm/TeamEfficiencyPerformance.hpp
---

各要素は値 $s_i,e_i$ を持つ。空でない選択集合について $s_i$ の総和と $e_i$ の最小値の積で評価する。 高々 $K$ 要素を選んだときの最大評価値を求める。

## API

`maximum_team_performance(workers,k)`。各 `PerformanceWorker{speed,efficiency}` は非負32ビット。空チームの評価は 0。値は法を取る前の整数で、真の最大値が `uint64_t` を超えれば `overflow_error`。人数は32ビット範囲内。

~~~cpp
#include "daily/algorithm/TeamEfficiencyPerformance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<PerformanceWorker> v{ {2,5}, {10,4}, {3,3}, {1,9}, {5,7}, {8,2} };
    assert(maximum_team_performance(v,2)==60);
}
~~~

## 正当性と計算量

効率の降順に候補を追加し、これまでの最大 $K$ 個の速度の合計を保持する。現在効率を掛けた値は、その速度集合の真の評価以下。最適集合の最低効率に達した時点では、最適集合以上の速度総和が利用可能なので、全候補の最大値は真の最適値に一致する。

人数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
