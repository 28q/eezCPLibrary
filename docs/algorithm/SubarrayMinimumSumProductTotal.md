---
title: 各区間の最小値と総和の積を全区間で合計する
documentation_of: ../../daily/algorithm/SubarrayMinimumSumProductTotal.hpp
---

整数列の各非空連続区間に対し、最小要素と要素和の積をとる。すべての区間についてこの値を足した結果を求める。

## API

`eez::daily::subarray_minimum_sum_product_total(a,mod)`

和を正の法で返す。負の値・重複最小値・合成数の法に対応する。 総和自体は作らず剰余で計算する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayMinimumSumProductTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subarray_minimum_sum_product_total({1,3,1,2},1000)==44);
}
~~~

## 成立する理由

同じ最小値では右側を代表にする。単調スタックで各位置が代表になる左右端の範囲を求める。区間和は二つの累積和の差なので、累積和をもう一度積算すれば一人の代表の寄与を定数回で合計できる。

**関連問題：** [LC2281](https://leetcode.com/problems/sum-of-total-strength-of-wizards/)
