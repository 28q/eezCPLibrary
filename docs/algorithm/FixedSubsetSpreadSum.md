---
title: 全ての定数個選択について最大値と最小値の差を足す
documentation_of: ../../daily/algorithm/FixedSubsetSpreadSum.hpp
---

符号付き整数の袋からちょうど $K$ 個を選ぶ。等しい値でも元の添字が異なれば別の選択とする。 全選択の最大値と最小値の差の総和を法 $10^9+7$ で求める。

## API

`fixed_subset_spread_sum(a,k)`。空選択・$K>N$ の結果は0。要素数は法未満。負数・重複可。

~~~cpp
#include "daily/algorithm/FixedSubsetSpreadSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{-3,1,4}; assert(fixed_subset_spread_sum(a,2)==14);
}
~~~

## 正当性と計算量

添字で同値を区別した整列順を固定する。整列後の $i$ 番目が最後に選ばれる組数は $\binom{i}{K-1}$、最初に選ばれる組数は $\binom{N-1-i}{K-1}$。その差を値に掛けて累積する。隣り合う二項係数を更新する逆数は一次漸化式で前計算する。

時間 $O(N\log N)$、空間 $O(N)$。
