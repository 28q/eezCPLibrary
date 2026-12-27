---
title: 選択数が区間内にある部分集合の最良平均値とその達成集合数を求める
documentation_of: ../../daily/algorithm/BestAverageCardinalityWindow.hpp
---

整数価値の品から $A$ 個以上 $B$ 個以下を選ぶ。品は同じ価値でも添字で区別する。 平均値の最大を既約分数で表し、それを達成する集合数を正確に返す。

## API

`best_average_cardinality_window(values,a,b)`。$1\le A\le B\le N\le50$、価値の絶対値は $10^{15}$ 以下。和・組合せ数とも整数で計算する。

~~~cpp
#include "daily/algorithm/BestAverageCardinalityWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=best_average_cardinality_window({6,6,6,2},2,3); assert(z.numerator==6 && z.denominator==1 && z.ways==4);
}
~~~

## 正当性と計算量

平均は大きい順に $A$ 個を取れば最大。境界値が最高値より低いなら、さらに取ると平均が下がるため、境界と同値の品の選択だけが自由。境界値が最高値なら、最高値の品だけを $A$ から許される上限まで取る全選び方を数える。

時間 $O(N^2)$、空間 $O(N)$。
