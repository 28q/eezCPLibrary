---
title: 二冪ずつ増加幅が変わる一斉加算で列を非減少にする
documentation_of: ../../daily/algorithm/ParallelPowerRoundIncrements.hpp
---

第 $t$ 回に好きな個数の相異なる位置を選び、それぞれに $2^{t-1}$ を加える。最少回数で列を非減少にし、各回どの位置を選ぶか復元できる形で返す。

## API

`eez::daily::parallel_power_round_increments(a)`

最少回数と点別のビットマスク。第 $t$ 回の選択は下から $t$ ビット目。 入力の値は任意の int。マスクは uint64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ParallelPowerRoundIncrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=parallel_power_round_increments({4,1,0}); assert(p.rounds==3 && p.mask[1]==3);
}
~~~

## 成立する理由

$T$ 回を経ると各点に加えられるのは独立に $0\ldots2^T-1$。各点より前の最大値まで埋める差が必要で、それ以上にする必要はない。最大の不足量のビット長が必要十分な回数。

**関連問題：** [CF1338A](https://codeforces.com/contest/1338/problem/A)
