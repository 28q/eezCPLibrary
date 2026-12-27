---
title: 長さと総和の積がしきい値未満の区間数を求める
documentation_of: ../../daily/algorithm/SubarrayLengthSumBudget.hpp
---

非負整数列の非空連続区間に対し、区間長と区間和の積を得点とする。得点がしきい値未満になる区間の総数を求める。

## API

`eez::daily::subarray_length_sum_budget(a,threshold)`

条件を満たす区間数を int64_t で返す。等号では数えない。 値 0 や非正のしきい値も扱う。得点そのものの積が 64 ビットを超えても比較可能。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayLengthSumBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subarray_length_sum_budget({2,1,4,3,5},10)==6);
}
~~~

## 成立する理由

要素は非負なので左端を固定して伸ばすほど得点は下がらない。右端ごとに条件を満たす最左の左端を二ポインタで進める。積の大小を除算に移し、オーバーフローを避ける。

**関連問題：** [LC2302](https://leetcode.com/problems/count-subarrays-with-score-less-than-k/)
