---
title: 毎日一つ生産器を起動し、最速で目標量に届く
documentation_of: ../../daily/algorithm/OverlappingProductionStreams.hpp
---

各日一台を選んで起動する。種類 $(t,d)$ の生産器は起動日から $t$ 日間、毎日 $d$ 個ずつ独立して生産する。同じ種類を何台でも起動できる。 累計生産量が目標に届く最初の日数を求める。

## API

`earliest_overlapping_production(types,goal)`。寿命・日産は非負32ビット。目標は非負64ビット。目標0は0日、正目標に届かないなら `nullopt`。

~~~cpp
#include "daily/algorithm/OverlappingProductionStreams.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {1,9},{4,4} }; assert(earliest_overlapping_production(a,30)==3);
}
~~~

## 正当性と計算量

締切まで残り $s$ 日の起動は他の日に影響しないため、最適寄与は $\max_i d_i\min(t_i,s)$。寿命の昇順で区切ると各区間の寄与は、期限切れ型の最大総量 $C$ と未達型の最高日産 $D$ による $\max(C,Ds)$。切替点で分けて定数列と等差列を足せる。区間和を順に調べ、到達区間内だけ日数を二分探索する。

種類数 $N$、目標 $H$ に対し時間 $O(N\log N+\log H)$、空間 $O(N)$（正目標）。
