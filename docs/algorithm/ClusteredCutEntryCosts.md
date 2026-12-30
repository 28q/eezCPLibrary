---
title: 先頭以外の切断位置の幅制限付き K 分割の区間先頭値和最小化
documentation_of: ../../daily/algorithm/ClusteredCutEntryCosts.hpp
---

整数列を $K$ 個の非空区間に分け、その先頭値を足す。最初の区間以外の開始位置の最大差が $D$ 以下となる最小値を求める。

## API

`eez::daily::clustered_cut_entry_costs(a,k,dist)`

最小 cost、全区間の開始位置 starts。不可能なら nullopt。 $K\ge1,D\ge0$。一つの区間なら追加の制約なし。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ClusteredCutEntryCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=clustered_cut_entry_costs({1,3,2,6,4,2},3,3); assert(q && q->cost==5);
}
~~~

## 成立する理由

開始位置0を除く K−1 個は必ず幅 D+1 の一つの窓に入る。各窓の安い K−1 個の和を二つの順序集合で維持し、最良窓の添字を最後に復元する。

**関連問題：** [LC3013](https://leetcode.com/problems/divide-an-array-into-subarrays-with-minimum-cost-ii/)
