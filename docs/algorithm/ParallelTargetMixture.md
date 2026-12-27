---
title: 流量と温度が異なる複数の水源を並列に使い、指定温度・体積を最短時間で作る
documentation_of: ../../daily/algorithm/ParallelTargetMixture.hpp
---

各水源には単位時間あたり流量と一定温度がある。各水源を必要な時間だけ同時に使い、ちょうど指定量・指定温度に混ぜる。 最短所要時間を浮動小数点で返し、不可能なら解なし。

## API

`parallel_target_mixture(sources,volume,target)`。体積・流量は同じ体積単位、温度には共通倍率を掛けた整数を使える。水源1000以下、温度・流量は各 $10^8$ 以下。体積0の所要時間は0。

~~~cpp
#include "daily/algorithm/ParallelTargetMixture.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<MixtureSource> a{ {2,0},{3,30} }; assert(parallel_target_mixture(a,8,15)==2);
}
~~~

## 正当性と計算量

単位時間の各水源の使用量を決め、その総量を最大化する。目標温度との差による熱の過不足を整数で比べ、寄与の少ない側は全て採用する。反対側は同じ熱を補うための体積が大きい（目標温度に近い）順に採るのが最適。目標温度の水は常に全量使える。得た最大流量で必要体積を割る。

時間 $O(N\log N)$、空間 $O(N)$。
