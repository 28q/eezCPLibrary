---
title: 点変更付き区間の内側の厳密な山と谷を数える
documentation_of: ../../daily/algorithm/DynamicStrictExtremaCounts.hpp
---

整数列の一点を変更しながら、指定半開区間の両端を除く位置で、両隣より大きい点と両隣より小さい点を数える。

## API

`eez::daily::DynamicStrictExtremaCounts(a)`

query(l,r) の first は山、second は谷。set(i,value) が点代入。 等高の隣接点は山・谷にならない。区間長が3未満なら双方0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、更新・照会 $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/DynamicStrictExtremaCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DynamicStrictExtremaCounts z({2,0,3,1}); assert(z.query(0,4).first==1 && z.query(0,4).second==1);
}
~~~

## 成立する理由

山と谷のフラグを独立な Fenwick 木で管理する。値変更でフラグが変わるのは変更位置とその左右だけ。照会時には区間の両端でない位置のフラグを合計する。

**関連問題：** [LC3187](https://leetcode.com/problems/peaks-in-array/)
