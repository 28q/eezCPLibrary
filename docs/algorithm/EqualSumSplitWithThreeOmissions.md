---
title: 三点を区切りとして除き、四つの区間の和をそろえる
documentation_of: ../../daily/algorithm/EqualSumSplitWithThreeOmissions.hpp
---

整数列に対し、三つの添字 $i<j<k$ を取り除いてできる四つの連続区間をすべて非空にし、それぞれの和を等しくできるかを求める。

## API

`eez::daily::equal_sum_split_with_three_omissions(a)`

可能なら区切りの 0 始まり添字を一組返す。不可能なら nullopt。 区切りの三要素はどの区間にも含めない。負数や 0 を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualSumSplitWithThreeOmissions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=equal_sum_split_with_three_omissions({2,9,2,8,2,7,2}); assert(p && (*p)[1]==3);
}
~~~

## 成立する理由

中央の区切りを固定すると、左二つの和が等しい候補と右二つの和が等しい候補は独立に列挙できる。共通の値を持つ候補があれば十分で、区間和は累積和で得る。

**関連問題：** [LC548](https://leetcode.com/problems/split-array-with-equal-sum/)
