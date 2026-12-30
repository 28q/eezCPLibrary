---
title: 一点更新後の最長同値連続区間と全区間の同値区間数総和
documentation_of: ../../daily/algorithm/EditableRunStatistics.hpp
---

整数列の一点を随時置き換える。現在の最長同値連の長さと、全ての非空区間について区間内の同値連数を足し合わせた値を答える。

## API

`eez::daily::EditableRunStatistics(a); set(i,x); longest(); all_subarray_runs()`

最長長 `longest()`、全区間の連数総和 `all_subarray_runs()`。 色や値は任意の int。64-bit 総和を保証するため $N\le3\cdot10^6$。不正な位置は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間 $O(N\log N)$、領域 $O(N)$、更新 $O(\log N)$、照会 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/EditableRunStatistics.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    EditableRunStatistics p({1,1,2}); assert(p.longest()==2 && p.all_subarray_runs()==8); p.set(2,1); assert(p.longest()==3 && p.all_subarray_runs()==6);
}
~~~

## 成立する理由

全ての非空区間はまず一連分を持つ。境目 $p$（位置 $p-1,p$ の値が異なる）は、それを跨ぐ区間 $p(N-p)$ 個でさらに一連を作る。一点更新では二箇所だけこの条件が変わり得る。境界集合と連長の多重集合を同時に分割・統合して最長も維持する。

**関連問題：** [CSES 1188](https://codeforces.com/problemset/problem/1715/C)
