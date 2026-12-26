---
title: 各区間和のビットANDが最大になる切れ目を復元する
documentation_of: ../../daily/algorithm/PartitionSumAndMaximum.hpp
---

非負整数列をちょうど $K$ 本の非空区間に分割する。各区間和のビット積を最大にし、その切れ目を求める。

## API

`eez::daily::partition_sum_and_maximum(a,k)`

最大のビットANDと各区間の右端（半開）。 空列は $K=0$ のみ（値は零とする）。$B$ は総和のビット長、零なら一。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(BKN^2)$ 時間、$O(KN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/PartitionSumAndMaximum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=partition_sum_and_maximum({1,2,3,4},2); assert(p.value==4);
}
~~~

## 成立する理由

上位ビットから順に、候補マスクを全区間和が同時に含めるか試す。マスクが決まれば使える区間は固定され、切れ目ごとの段数 DP で判定できる。最後のマスクで親をたどる。

**関連問題：** [CF981D](https://codeforces.com/contest/981/problem/D)
