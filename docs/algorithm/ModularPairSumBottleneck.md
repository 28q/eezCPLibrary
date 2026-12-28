---
title: 全要素を二人組に分け、組和の剰余の最大値を最小化する
documentation_of: ../../daily/algorithm/ModularPairSumBottleneck.hpp
---

法 $M$ と $[0,M)$ にある偶数個の値を、要素を余らせずペアにする。 各ペアの和を $M$ で割った余りの最大値を最小化し、元の添字の組も返す。

## API

`modular_pair_sum_bottleneck(values,m)`。正の32ビット法、ペアの添字は0始まり。空なら0。

~~~cpp
#include "daily/algorithm/ModularPairSumBottleneck.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,1,5,8};auto z=modular_pair_sum_bottleneck(a,9);assert(z.first==4 && z.second.size()==2);
}
~~~

## 正当性と計算量

昇順に並べると、通常和が法をまたがない組を左、またぐ組を右に集め、各側の両端を組にする最適解がある（下記の公式解説 図5・6の二組交換補題）。境界を左に動かすと左側の対応する和も右側の対応する和も増えない。右側が増えた分の組では、法をまたいだ後の剰余は元の左側の最大和以下である。よって、右側の全組が法をまたげる最も左の境界を二分探索する。

時間 $O(N\log N)$、空間 $O(N)$。詳しい交換補題は [AGC032 公式解説](https://img.atcoder.jp/agc032/editorial.pdf) 。
