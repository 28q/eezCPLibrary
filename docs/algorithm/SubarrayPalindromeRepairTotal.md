---
title: 全ての部分区間の回文化に必要な一点置換数の総和
documentation_of: ../../daily/algorithm/SubarrayPalindromeRepairTotal.hpp
---

各連続部分列について、一点の値を自由に置き換えて回文にする最少手数を求め、その全区間での総和を返す。区間同士の変更は独立とする。

## API

`eez::daily::subarray_palindrome_repair_total(a)`

全ての非空部分列の修正回数の総和。 符号付き・重複値を許す。64-bit 合計の保証のため $N\le3\cdot10^6$、超過は `length_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 異なる値が $D$ 種類のとき時間 $O(N\log(D+2))$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayPalindromeRepairTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subarray_palindrome_repair_total({1,2,1})==2);
}
~~~

## 成立する理由

異なる位置 $i<j$ を対称位置にする区間は $\min(i+1,N-j)$ 個ある。全対の寄与を足し、同値対だけ引けばよい。同じ値の出現位置を左から走査すると境界 $N-j$ は単調に小さくなる。出現位置の累積和を使えば同値対の寄与もグループごとに線形で合計できる。

**関連問題：** [ABC290E](https://atcoder.jp/contests/abc290/tasks/abc290_e)
