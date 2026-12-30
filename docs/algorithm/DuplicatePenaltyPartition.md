---
title: 基本費用と区間内で重複する値の全出現数の和による最小分割費用
documentation_of: ../../daily/algorithm/DuplicatePenaltyPartition.hpp
---

列を非空ブロックに分割する。一ブロックの費用を基本料金と、そのブロックで二回以上出現する各値の出現総数との和とし、総費用最小の分割を求める。

## API

`eez::daily::duplicate_penalty_partition(a,base)`

最小費用と各ブロックの半開右端。 値は任意の `int`。基本料金は非負の `int`。空列の最小費用は零。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DuplicatePenaltyPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=duplicate_penalty_partition({1,2,1,2,1,3,3},2); assert(p.cost==8 && p.ends.back()==7);
}
~~~

## 成立する理由

同じ値の直近二回の位置が $q<p$ のとき、末尾に三個目以降を加えると、始点が $q$ 以下なら料金が一増え、$(q,p]$ では二増え、それより右は不変。開始位置別の最適費用に二つの区間加算をして最小値を読む。

**関連問題：** [LC2547](https://leetcode.com/problems/minimum-cost-to-split-an-array/)
