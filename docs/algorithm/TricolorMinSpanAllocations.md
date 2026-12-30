---
title: 三色の位置列の一対一割当で組内位置幅の総和最小化と達成数
documentation_of: ../../daily/algorithm/TricolorMinSpanAllocations.hpp
---

三色が同数ずつ並んでいる。区別する各人に三色一個ずつ配り、各人の最大位置と最小位置の差を足す。 幅の合計の最小値と、達成する割当数を指定法で返す。

## API

`tricolor_min_span_allocations(s,mod=998244353)`。色はR/G/B、長さ300万以下。

~~~cpp
#include "daily/algorithm/TricolorMinSpanAllocations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=tricolor_min_span_allocations("RGBRGB");assert(z.first==4 && z.second==2);
}
~~~

## 正当性と計算量

幅の合計は各境界をまたぐ人数の和である。各色を既に持つ人の集合を、現在の色数順に包含するよう保つと、すべての境界で「最多色数−最少色数」の下限を達成する。逆にこの下限の等号には、最多色と最少色を持つ集合の間に中間色集合が入る必要がある。次の玉を入れられるのは、次に大きい集合との差集合（最大なら全員との差）である。

時間 $O(N)$、空間 $O(1)$。
