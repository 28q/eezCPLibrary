---
title: 損失付き要素間移送による最大共通値の厳密計算
documentation_of: ../../daily/algorithm/LossyLiquidLeveling.hpp
---

各容器の液量と移送時に届く割合 $p/100$ が与えられる。量は実数単位で分けられる。 すべての容器を同じ液量にできる最大値を既約分数として求める。

## API

`max_equal_liquid(volumes,retained_percent)` は `(numerator,denominator)`。保持率は 0..100、入力は非空・非負32ビット。液量総和・個数の100倍は64ビット以内。

~~~cpp
#include "daily/algorithm/LossyLiquidLeveling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{0,10}; auto [p,q]=max_equal_liquid(a,50); assert(p==10 && q==3);
}
~~~

## 正当性と計算量

目標 $t$ が可能であるには、不足の合計が余剰の合計の $p/100$ 以下でなければならない。最大値では等号となり、余剰を不足へ直接送れば達成できる。整列後、低い側 $i$ 個と高い側 $N-i$ 個を仮定すると $t=(100S_L+pS_H)/(100i+p(N-i))$。この値が境界の両側の間なら仮定と一致する。保持率 0 の解は初期最小量。

時間 $O(N\log N)$、空間 $O(N)$。
