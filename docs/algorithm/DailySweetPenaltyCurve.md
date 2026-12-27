---
title: 食べる日ごとに単価が増す菓子で、選ぶ個数すべての最小負担を求める
documentation_of: ../../daily/algorithm/DailySweetPenaltyCurve.hpp
---

各菓子は一個だけあり、一日に高々 $M$ 個を選べる。日 $d$ は1始まり、価値 $x$ の菓子をその日に選ぶ負担は $dx$。 ちょうど $k$ 個を選ぶ最小負担を $k=0,\ldots,N$ について返す。

## API

`daily_sweet_penalty_curve(values,m)`。$M$ は正、価値は32ビット非負。正確な答えが64ビットを超える場合は例外。

~~~cpp
#include "daily/algorithm/DailySweetPenaltyCurve.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,1,2}; assert((daily_sweet_penalty_curve(a,2)==std::vector<std::uint64_t>{0,1,3,7}));
}
~~~

## 正当性と計算量

安い方から $k$ 個を選び、その中では高いものを早い日に食べるのが交換法により最善。その $k$ 個にまず一日分を課し、大きい方から $M$ 個を除いた前方にはさらに同じ問題の費用が掛かる。整列した接頭和と $M$ 個前の答えだけで全件を計算できる。

時間 $O(N\log N)$、空間 $O(N)$。
