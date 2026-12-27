---
title: 一種類だけを複数購入するとき、複数の必要性能を厳密に超える最少予算を求める
documentation_of: ../../daily/algorithm/HomogeneousUnitThresholds.hpp
---

各機種は正の単価と一台の性能を持つ。予算内で選べる機種は一種だけだが、その機種は何台でも買え、性能は加算される。 予算上限まで前処理し、指定性能を厳密に超える最小費用を返す。届かない場合は解なし。

## API

`HomogeneousUnitThresholds(budget,offers).above(goal)`。予算100万以下、単体性能 $10^{12}$ 以下。購入費は正。

~~~cpp
#include "daily/algorithm/HomogeneousUnitThresholds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,std::uint64_t>> a{ {3,8},{5,13} }; HomogeneousUnitThresholds f(10,a); assert(f.above(16)==9);
}
~~~

## 正当性と計算量

同じ単価では性能最大の機種だけを残す。単価の正倍数費用に同型複数個の性能を配り、予算順に累積最大を取る。実現可能性能は単調なので厳密な上界探索で最少予算を返せる。

予算 $C$、機種数 $N$ として前処理時間 $O(N+C\log(C+1))$、空間 $O(C)$。各照会 $O(\log(C+1))$。
