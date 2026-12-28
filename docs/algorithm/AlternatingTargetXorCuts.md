---
title: 二種類の指定 XOR が交互に現れる区間分割を数える
documentation_of: ../../daily/algorithm/AlternatingTargetXorCuts.hpp
---

32ビット列を非空区間に分け、区間 XOR が先頭から $U,V,U,V,\ldots$ となる分割を数える。

## API

`eez::daily::alternating_target_xor_cuts(a,u,v)`

奇数本 odd、偶数本 even で終わる分割数を法1000000007で返す。空列は0本の1通り。U=Vも可。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingTargetXorCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=alternating_target_xor_cuts({2,3,1,4},1,5); assert(p.odd+p.even==1);
}
~~~

## 成立する理由

累積 XOR と前の区間数の偶奇により、過去の分割を集計する。最後の区間の XOR が次の目標となる累積キーだけを参照する。

**関連問題：** [LC3811](https://leetcode.com/problems/number-of-alternating-xor-partitions/)
