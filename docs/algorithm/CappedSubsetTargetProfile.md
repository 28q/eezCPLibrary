---
title: 全上限 x に対する min(A[i],x) の部分集合和判定
documentation_of: ../../daily/algorithm/CappedSubsetTargetProfile.hpp
---

非負整数列の各要素を $\min(A_i,x)$ に置き換える。各 $x=1,\ldots,N$ について部分集合和を $K$ にできるか判定する。

## API

`eez::daily::capped_subset_target_profile(a,k)`

戻り列[x−1]が上限 x の真偽。K は非負、空集合も許す。

**計算量：** $O(N(K+1))$ 時間、$O(N+K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CappedSubsetTargetProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((capped_subset_target_profile({4,3,2,4},5)==std::vector<bool>{false,false,true,true}));
}
~~~

## 成立する理由

上限未満の項を通常の部分集合 DP に一度ずつ加える。残った各項は全て x なので、その採用数を試せばよい。

**関連問題：** [LC3685](https://leetcode.com/problems/subsequence-sum-after-capping-elements/)
