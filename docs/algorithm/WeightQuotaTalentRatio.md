---
title: 最低総重量を満たしながら単位重量あたりの能力を最大化する
documentation_of: ../../daily/algorithm/WeightQuotaTalentRatio.hpp
---

各品は正の重さと非負の能力を持ち、高々一度使える。選んだ品の総重量は $W$ 以上でなければならない。 能力総和を重量総和で割った値の最大値について、指定倍率を掛けた床を整数で求める。

## API

`weight_quota_talent_ratio(items,w,scale=1000,state_limit=2000000)`。$W$, scale は正。最低重量に届かないとき `nullopt`。重さ・能力は32ビット。比較用の和が符号付き64ビットで安全に表現できる範囲を要求する。

~~~cpp
#include "daily/algorithm/WeightQuotaTalentRatio.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {3,5},{1,4} }; assert(weight_quota_talent_ratio(a,4)==2250);
}
~~~

## 正当性と計算量

整数比率 $r$ が達成可能である条件は重さ条件を満たす組で $\sum(\text{scale}\,t_i-rw_i)\ge0$ となること。総重量の状態は最低重量に達したら同じ状態にまとめ、その一次式の最大値を0/1 DPで求める。二分探索の上端は単独品の比率の最大でよく、比較は全て整数で行う。

単独比率の上界 $V$、品数 $N$ として時間 $O(NW\log(V+2))$、空間 $O(W)$。
