---
title: 端点の共有だけを許す線分集合を本数別に数える
documentation_of: ../../daily/algorithm/TouchingSegmentSetCounts.hpp
---

一直線に並ぶ $N$ 点から、両端が異なる線分を選ぶ。異なる線分の内部が重ならず、端点の共有は許すとき、選んだ本数ごとの集合数を求める。

## API

`eez::daily::touching_segment_set_counts(n,kmax)`

0 本から kmax 本までの件数を $10^9+7$ で割って返す。 $N,kmax\ge0$。空集合は 1 通り。$k=\min(kmax,N-1)>0$ なら $N+k-1<10^9+7$ が必要。

**計算量：** $O(N+K+\log p)$ 時間、$O(N+K)$ 空間。$K=kmax$, $p=10^9+7$。

## 使用例

~~~cpp
#include "daily/algorithm/TouchingSegmentSetCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=touching_segment_set_counts(4,3); assert(q==std::vector<int>({1,6,5,1}));
}
~~~

## 成立する理由

左から $a_1<b_1\le a_2<b_2\le\cdots$ と並べ、第 $j$ 線分の両端に $j-1$ を足す。$N+k-1$ 点から厳密に増加する $2k$ 点を選ぶこととの全単射なので、階乗表で各二項係数を得る。

**関連問題：** [LC1621](https://leetcode.com/problems/number-of-sets-of-k-non-overlapping-line-segments/)
