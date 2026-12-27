---
title: 区間内の異値を予算内で消して最長の同値列を残す
documentation_of: ../../daily/algorithm/EqualRunWithDeletionBudget.hpp
---

整数列の一つの連続区間を選び、高々 $K$ 個の要素を消して残りを一種類の値だけにする。消去後に残せる最大個数を求める。

## API

`eez::daily::equal_run_with_deletion_budget(values,k)`

最大個数、元区間、残す値、消す添字を返す。全体の最長部分列に対する編集距離とは異なる。 $K\ge0$、削除は区間内だけ。空列は空区間・長さ 0。同じ残存数なら元区間の端点を辞書順最小（両端に不要な異値を含めない）。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualRunWithDeletionBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=equal_run_with_deletion_budget({1,3,2,3,1,3},3); assert(q.kept==3 && q.value==3);
}
~~~

## 成立する理由

同じ値の出現列で、最初から最後の添字間にある異値数は区間長から出現数を引けばよい。各値の出現列を尺取りし、左端を進めて異値数を予算内に収める。

**関連問題：** [LC2831](https://leetcode.com/problems/find-the-longest-equal-subarray/)
