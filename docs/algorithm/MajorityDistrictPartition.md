---
title: 長さ K 以下の連続分割で区間和が非正の区間数を最小化
documentation_of: ../../daily/algorithm/MajorityDistrictPartition.hpp
---

整数の支持差が並ぶ列を長さ $K$ 以下の非空区間に分ける。和が正でない区間の個数を最少化する。

## API

`eez::daily::majority_district_partition(votes, k)`

不成功区間の最少個数と、分割の右端。 得票差は符号付き int。正の幅制限が必要。空列には空分割。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/MajorityDistrictPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=majority_district_partition({1,-1,1},3); assert(p.failed==0);
}
~~~

## 成立する理由

直前の区切り $j$ は $i-K\le j<i$。この中でそれ以前の不成功数が最小のものを考え、同点なら累積和が最小のものを選ぶ。それでも新しい区間が不成功なら、以前の不成功数が一つ多い候補はせいぜい同点である。よって二つ組の辞書順最小候補一つで足りる。

**関連問題：** [USACO 2019 January Platinum Redistricting](https://usaco.org/index.php?page=viewproblem2&cpid=900)
