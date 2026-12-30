---
title: 区間番号と累積総和に比例する重み付き分割費用の最小化
documentation_of: ../../daily/algorithm/EscalatingPrefixPartition.hpp
---

二つの非負列と係数 $k$ を与える。第 j 区間が半開区間 [l,r) のとき、費用は（r までの値の累計＋kj）×区間内の重み和。全体を非空区間に分ける最少費用を求める。

## API

`eez::daily::escalating_prefix_partition(values,weights,fee)`

cost と、選んだ全区間の半開終端 ends。区間番号は1始まり。 各値・重み・fee は非負。重み総和に値総和または fee を掛けた値が $10^{18}$ 以下。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 回の直線操作・64ビット有理比較、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EscalatingPrefixPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=escalating_prefix_partition({3,1,4},{4,6,6},1); assert(q.cost==110);
}
~~~

## 成立する理由

区間番号による料金は切れ目ごとに、その後の全重みへ fee を足すと数え直せる。同じ右端の候補は左端の累積重みを傾きとする直線になり、傾きも照会座標も単調なため両端キューで最小を取れる。

**関連問題：** [LC3500](https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/)
