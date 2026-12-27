---
title: 所定個数を外したあとの全員を組にし、組内の値の差の総和を最小にする
documentation_of: ../../daily/algorithm/OptionalPairDistanceSum.hpp
---

一次元の整数を持つ人から $K$ 人を自由に除外し、残った全員を二人ずつ組にする。 各組の絶対差の総和の最小値を返す。残人数が負または奇数なら解なし。

## API

`optional_pair_distance_sum(values,omit)`。符号付き32ビット値100万件まで。最大の差を抑えるボトルネック問題ではない。

~~~cpp
#include "daily/algorithm/OptionalPairDistanceSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{0,10,13,30}; assert(optional_pair_distance_sum(a,2)==3);
}
~~~

## 正当性と計算量

選択済みの人は値順に隣どうしを組にすれば最適（交差・包含している組は隣接組へ解き直せる）。整列して左から処理し、除外数別に最小費用を持つ。選ぶ人数が奇数番なら値を引き、偶数番なら値を足すと各対の差になる。あるいは除外して費用不変。

時間 $O(N\log N+N(K+1))$、空間 $O(N+K)$。
