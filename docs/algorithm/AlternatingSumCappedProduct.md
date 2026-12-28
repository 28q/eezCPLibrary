---
title: 指定交互和の非空部分列の積を上限内で最大化する
documentation_of: ../../daily/algorithm/AlternatingSumCappedProduct.hpp
---

非負整数列から非空部分列を選び、先頭からの交互和が指定値となり、かつ各項の積が上限以下となる最大積を求める。

## API

`eez::daily::alternating_sum_capped_product(a,k,limit)`

達成不能は nullopt。値と上限は非負、総和の2倍と上限+2は int 内。

**計算量：** $S=\sum A$, $W=\lceil(2S+1)/64\rceil$ として $O(N(L+2)W)$ 時間、$O((L+2)W)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingSumCappedProduct.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(alternating_sum_capped_product({1,2,3},2,10)==6);
}
~~~

## 成立する理由

積と選択長の偶奇別に、交互和をビット集合にする。上限超過の積も一状態にまとめて残す。これにより後ろの0で積が上限内に戻る経路を失わない。

**関連問題：** [LC3509](https://leetcode.com/problems/maximum-product-of-subsequences-with-an-alternating-sum-equal-to-k/)
