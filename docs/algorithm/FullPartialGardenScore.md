---
title: 単位加算予算内の閾値達成数と未達要素最小値の重み付き最大化
documentation_of: ../../daily/algorithm/FullPartialGardenScore.hpp
---

各庭の花を予算の範囲で一つずつ増やせる。目標本数以上の庭ごとに固定点、未達の庭があればその最低本数に比例した点を得る。 両者の和を最大化する。

## API

`full_partial_garden_score(gardens,extra,target,full,partial)`。target は正。花数・件数・配点は非負32ビット、追加予算は非負64ビット。最適点が64ビットを超す場合は `overflow_error`。

~~~cpp
#include "daily/algorithm/FullPartialGardenScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,3,1,1}; assert(full_partial_garden_score(a,7,6,12,1)==14);
}
~~~

## 正当性と計算量

満杯にする未達の庭が小さく、満杯にしない庭がそれより大きければ役割を交換できる。必要な追加本数は増えない（小さい庭は未達群の目標最低量まで増やせばよい）。従って満杯にするのは整列後の接尾辞で足りる。各接尾辞の費用を順に引き、残りの庭を同じ最低量まで持ち上げる費用を累積和と下限検索で計算する。

時間 $O(N\log N\log(T+2))$、空間 $O(N)$。$T$ は目標本数。
