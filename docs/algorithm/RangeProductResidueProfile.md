---
title: 点更新付き区間で積の剰余別に部分区間を数える
documentation_of: ../../daily/algorithm/RangeProductResidueProfile.hpp
---

小さい法と整数列に対して、点を変更しながら任意の半開区間の非空接頭辞・接尾辞・全部分区間の積を剰余別に数える。

## API

`eez::daily::RangeProductResidueProfile(a,m)`

query(l,r) は product, prefix, suffix, windows。set(i,x) は点代入。空区間の部分区間数は0。 $1\le M\le32$。値は負でもよく、整数積そのものは作らない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(NM^2)$、照会・更新 $O(M^2\log N)$、空間 $O(NM)$。

## 使用例

~~~cpp
#include "daily/algorithm/RangeProductResidueProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RangeProductResidueProfile t({2,3,4},3); auto q=t.query(0,3); assert(q.windows[0]==4); t.set(1,2); assert(t.query(0,3).windows[0]==0);
}
~~~

## 成立する理由

隣接する二領域を結ぶと、境界をまたぐ各区間は左の非空接尾辞と右の非空接頭辞の組に一意に対応する。各剰余の組を掛けて分類する。この集計をセグメント木に載せる。

**関連問題：** [LC3524](https://leetcode.com/problems/find-x-value-of-array-i/)
