---
title: 部分列削除で両斜面を持つ厳密な山形を残す
documentation_of: ../../daily/algorithm/MaximumStrictMountainRetention.hpp
---

任意の位置を削除し、少なくとも一回ずつ狭義増加と狭義減少をする山形列を作る。元の順序を保ち、残す個数を最大化する。

## API

`eez::daily::maximum_strict_mountain_retention(a)`

最長山形を実現する元の添字列。構成できない場合は `nullopt`。 左右の斜面はともに空にできない。重複値・負値を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumStrictMountainRetention.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=maximum_strict_mountain_retention({2,1,1,5,6,2,3,1}); assert(p && p->size()==5);
}
~~~

## 成立する理由

各頂点を終端とする最長の狭義増加部分列と、逆向きに同じ処理を行った狭義減少列を計算する。共通の頂点で長さを足し、頂点の重複分 1 を引く。両側長が 2 以上の最大候補で復元する。

**関連問題：** [LC1671](https://leetcode.com/problems/minimum-number-of-removals-to-make-mountain-array/)
