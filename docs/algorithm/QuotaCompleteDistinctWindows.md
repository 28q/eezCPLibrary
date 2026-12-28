---
title: ちょうど K 種類が各 M 回以上ある区間を右端別に数える
documentation_of: ../../daily/algorithm/QuotaCompleteDistinctWindows.hpp
---

整数列から、ちょうど $K$ 種の値が現れ、そのそれぞれが $M$ 回以上ある区間を数える。

## API

`eez::daily::quota_complete_distinct_windows(a,k,m)`

各右端で終わる該当区間数を返す。K,M は正。負の要素・重複を許す。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/QuotaCompleteDistinctWindows.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=quota_complete_distinct_windows({1,2,1,2,2},2,2); assert(p[3]+p[4]==2);
}
~~~

## 成立する理由

各値が1回以上 M 回未満現れる左端帯を、右端の追加に伴って更新する。種類数がちょうど K の左端帯は二つの窓の差で得られ、その帯で違反数0の位置数を区間加算木から取り出す。

**関連問題：** [LC3859](https://leetcode.com/problems/count-subarrays-with-k-distinct-integers/)
