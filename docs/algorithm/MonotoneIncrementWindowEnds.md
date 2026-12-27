---
title: 加算予算内で非減少にできる連続区間の終端を求める
documentation_of: ../../daily/algorithm/MonotoneIncrementWindowEnds.hpp
---

整数列の区間内で、一点を 1 増やす操作を高々 $K$ 回行える。各開始位置から、非減少列に直せる最長区間を求める。

## API

`eez::daily::monotone_increment_window_ends(a,k)`

出力 [l] は最長の半開区間 [l,r) の r。$\sum_l(r-l)$ は全区間数。 $K\ge0$。各区間の操作は他区間と独立。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MonotoneIncrementWindowEnds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto r=monotone_increment_window_ends({3,1,2},2); assert(r[0]==2 && r[1]==3);
}
~~~

## 成立する理由

修正後は各位置の接頭最大にそろえるのが最安。左端を右から追加すると、低い先頭ブロックだけが持ち上がる。各ブロックの高さ・長さで加算量を更新し、予算超過中は右端を縮める。各点は両端で高々定数回処理する。

**関連問題：** [LC3420](https://leetcode.com/problems/count-non-decreasing-subarrays-after-k-operations/)
