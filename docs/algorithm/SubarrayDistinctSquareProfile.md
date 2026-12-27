---
title: 各右端で区間の相異値数の二乗を合計する
documentation_of: ../../daily/algorithm/SubarrayDistinctSquareProfile.hpp
---

整数列の各非空区間について、そこに含まれる値の種類数の二乗を考える。右端ごとの和と全体の和を指定法で求める。

## API

`eez::daily::subarray_distinct_square_profile(values,mod=1000000007)`

区間の個数ごとでなく、種類数の二次モーメントを集計する。 法は正 int。空列では合計 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayDistinctSquareProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subarray_distinct_square_profile({1,2,1}); assert(q.total==15);
}
~~~

## 成立する理由

右端の新しい値の直前出現より後の左端でだけ、種類数 $c$ が 1 増える。その区間で二乗和は $2\sum c+$ 区間長だけ増える。左端ごとの種類数を区間加算・区間和で管理する。

**関連問題：** [LC2916](https://leetcode.com/problems/subarrays-distinct-element-sum-of-squares-ii/)
