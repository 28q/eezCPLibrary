---
title: 区間最小値と区間和の積が最大になる区間を求める
documentation_of: ../../daily/algorithm/MaximumSignedSubarrayMinProduct.hpp
---

符号付き整数列の非空連続区間について、区間最小値と区間和の積を最大化する。

## API

`eez::daily::maximum_signed_subarray_min_product(values)`

最大積と達成区間を返す。同じ積なら左端・右端の辞書順。空なら nullopt。 最大積は単項区間により非負。uint64_t に収まらなければ overflow_error。区間は半開。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumSignedSubarrayMinProduct.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=maximum_signed_subarray_min_product({-5,1,-3}); assert(q && q->product==35);
}
~~~

## 成立する理由

最小値を担う位置を一つ固定すると、選び得る左右端は独立した範囲になる。最小値が正なら区間和を最大化し、負なら最小化する。二つの範囲の累積和の極値を照会すれば、負値を含む場合も正しく扱える。

**関連問題：** [LC1856](https://leetcode.com/problems/maximum-subarray-min-product/)
