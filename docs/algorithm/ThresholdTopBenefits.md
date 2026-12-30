---
title: 各要素より条件値が小さい候補から高々 K 個の最大利得和
documentation_of: ../../daily/algorithm/ThresholdTopBenefits.hpp
---

各品には条件値 $a_i$ と利得 $b_i$ がある。品 $i$ の候補は $a_j<a_i$ となる品に限る。 各品ごとに候補から高々 $K$ 個を選んで得られる最大利得総和を元順で返す。

## API

`threshold_top_benefits(items,k)` は各品の（条件値,利得）の列に対し64ビット和を返す。両方符号付き32ビット、品数は32ビット以内。負の利得は選ばなくてよい。

~~~cpp
#include "daily/algorithm/ThresholdTopBenefits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> a{ {1,4},{1,6},{3,2} }; assert((threshold_top_benefits(a,1)==std::vector<std::uint64_t>{0,0,6}));
}
~~~

## 正当性と計算量

条件値の昇順に同値ブロックをまとめる。従前に登録した正の利得のうち上位 $K$ 個を最小ヒープと総和で保つ。ブロック内の全回答を記録してから当該ブロックを一括登録するため、不等号が厳密に保たれる。

時間 $O(N\log N)$、空間 $O(N)$。
