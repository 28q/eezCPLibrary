---
title: 同値2・3項または公差1の3項への連続分割の可否
documentation_of: ../../daily/algorithm/EqualOrRunTiling.hpp
---

整数列を、同じ値の 2 個、同じ値の 3 個、または公差 1 の増加する 3 個のブロックに分割できるか判定する。

## API

`eez::daily::equal_or_run_tiling(a)`

分割可能なら各ブロックの右端（0 始まり、右端を含まない）。 空列には空分割を返す。分割不能な場合は `nullopt`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/EqualOrRunTiling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(equal_or_run_tiling({4,4,4,5,6}).has_value()); assert(!equal_or_run_tiling({1,1,1,2}));
}
~~~

## 成立する理由

左から各接頭辞の末尾に置ける長さ 2 または 3 の全タイルを試す。タイルを剥いだ接頭辞が分割可能であることが必要十分である。遷移元をたどって分割を復元する。

**関連問題：** [LC2369](https://leetcode.com/problems/check-if-there-is-a-valid-partition-for-the-array/)
