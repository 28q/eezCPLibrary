---
title: 一点の全量の右隣への移送による最小変換回数
documentation_of: ../../daily/algorithm/IndivisibleRightBulkPush.hpp
---

非負整数列 P の位置 i の全量を i+1 に加算し、P[i]=0 とする操作で目標列 Q に一致させる最小操作回数を求める。 最小手数と圧縮した左から右への掃引列。

## API

`eez::daily::indivisible_right_bulk_push(p,q)`

一部だけ送ること、受け取った後に混ざった荷を分けることはできない。各 sweep は first から destination−1 の各点で全量を右送する。不正・不能は std::nullopt。

**計算量：** $O(N)$ 時間、圧縮出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IndivisibleRightBulkPush.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,0,0},q{0,0,1,2};
    auto a=indivisible_right_bulk_push(p,q);
    assert(a && a->moves==4 && a->sweeps[0].destination==3);
}
~~~

## 成立する理由

各開始荷は分裂できず追い越しもできない。したがって各正の目標荷は、元の正の荷を順にその質量まで足した一意の連続群である。一番右の出発点が目的地より右なら不能。群の最左の荷は目的地まで全ての辺を通る必要があり、別目的地の荷とは同じ操作で運べない。目的地の右側の群から順に、各群を最左から掃いてまとめればこの下界を達成する。
