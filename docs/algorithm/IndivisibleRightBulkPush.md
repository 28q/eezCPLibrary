---
title: ある位置の全量をまとめて一つ右へ送る
documentation_of: ../../daily/algorithm/IndivisibleRightBulkPush.hpp
---

非負列 P のある位置の中身を全部まとめて右隣へ送る操作で Q に一致させる。 最小手数と圧縮した左から右への掃引列。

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
