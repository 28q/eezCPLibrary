---
title: 切り上げ半減・条件付き定数減算の回数制約付き最小配列和
documentation_of: ../../daily/algorithm/HalfSubtractArrayBudget.hpp
---

非負整数列 $A$ と非負整数 $K,H,S$ に対し、各 $A_i$ を $\lceil A_i/2\rceil$ にする操作を全体で高々 $H$ 回、$A_i\ge K$ のとき $A_i-K$ にする操作を高々 $S$ 回行う。各要素には各種類を高々1回適用でき、順序は自由。最終的な $\sum_i A_i$ の最小値を求める。

関連する一般版: [半減・定数減算の回数制約付き最小和](OrderedDualDiscounts.hpp.html)。

## API

`eez::daily::half_subtract_array_budget(a,k,halves,subs)`

操作後の最小総和を int64_t で返す。両方使える項では順序も選ぶ。 要素・定数・操作予算は非負 int。予算は $N$ に丸めてよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(H+1)(S+1))$ 時間、$O((H+1)(S+1))$ 空間。$H,S$ は二つの予算。

## 使用例

~~~cpp
#include "daily/algorithm/HalfSubtractArrayBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(half_subtract_array_budget({2,8,3,19,3},3,1,1)==23);
}
~~~

## 成立する理由

各項の操作は他項に影響しない。未使用・片方・両方の最良削減量を計算し、二つの回数予算に対するナップサック DP で合計削減量を最大化する。

**関連問題：** [LC3366](https://leetcode.com/problems/minimum-array-sum/)
