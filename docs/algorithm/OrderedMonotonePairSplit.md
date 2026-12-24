---
title: 各値を非減少列と非増加列の和に分ける
documentation_of: ../../daily/algorithm/OrderedMonotonePairSplit.hpp
---

各位置で非負整数 $P_i=A_i+B_i$ に分け、A は非減少、B は非増加、かつ A の位置別範囲を満たす。 分解総数の剰余と、一つの実現する二列。

## API

`eez::daily::ordered_monotone_pair_split(p,lo,hi,mod,budget)`

0≤lo[i]≤hi[i]≤P[i]。任意の正の uint32_t 法を使用可。不能・不正は std::nullopt。剰余 0 でも解があるときは二列を返す。既定 2000 万更新を超えれば std::length_error。

**計算量：** $H=\max hi_i$ として $O(N(H+1))$ 時間、出力込み $O(N+H)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedMonotonePairSplit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,2},lo{0,0},hi{2,2};
    auto a=ordered_monotone_pair_split(p,lo,hi,6);
    assert(a && a->count==0 && a->increasing.size()==2);
}
~~~

## 成立する理由

二列の単調性を合わせると $A_i-A_{i-1}\ge\max(0,P_i-P_{i-1})$。各位置の最小の許される先頭値を順に取れば実現性と一解が得られる。総数は A の末尾値ごとに DP し、この上昇幅を満たす直前値の接頭和だけを加える。
