---
title: 選ぶ位置の間隔に上限がある最大部分列和
documentation_of: ../../daily/algorithm/GapLimitedSubsequenceSum.hpp
---

整数列から空でない部分列を選び、連続して選ぶ添字の差を $K$ 以下とする。要素和を最大化する添字列を求める。

## API

`eez::daily::gap_limited_subsequence_sum(a,k)`

最大和と元の添字列。空入力なら nullopt。 負値を許し、全て負なら一番大きい一要素を残す。$K=0$ もその一要素だけを許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/GapLimitedSubsequenceSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=gap_limited_subsequence_sum({10,2,-10,5,20},2); assert(p && p->sum==37);
}
~~~

## 成立する理由

最後の位置を固定した最良値は、直前 $K$ 位置の最良値の最大と 0 の大きい方に現在値を足したもの。単調 deque で最大とその前駆位置を維持する。

**関連問題：** [LC1425](https://leetcode.com/problems/constrained-subsequence-sum/)
