---
title: 開始位置ごとに終点が決まった区間加算
documentation_of: ../../daily/algorithm/StartAnchoredUnitIntervals.hpp
---

列 $P,Q$ と各始点に対応する終点 $R_i$ に対し、区間 $[i,R_i)$ への 1 加算で一致させるための各始点の使用回数を求める。

## API

`eez::daily::start_anchored_unit_intervals(p,q,end)`

0-based 半開。end[i]==i は使用不可。全長が一致しない、不正な終点がある、または到達不能なら `std::nullopt`。times[i] は圧縮した回数であり、総回数が大きくても一手ずつ出力しない。 $N>\mathrm{INT\_MAX}$ は `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/StartAnchoredUnitIntervals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0}, q{2,3,1}, r{2,3,3};
    auto a=start_anchored_unit_intervals(p,q,r);
    assert(a && a->moves==3 && a->times[1]==1);
}
~~~

## 成立する理由

左から走査すると、すでに始まって現在位置を覆う加算数が既知になる。不足分は始点 $i$ の区間でしか補えない。負の不足・使用不可の始点での正の不足を棄却し、終了位置に回数を予約する。各回数は強制されるので到達した解は最短。
