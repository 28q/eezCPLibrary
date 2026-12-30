---
title: 長さ K 以下の区間の最大値による上書き後の総和最大化
documentation_of: ../../daily/algorithm/BlockMaximumBroadcast.hpp
---

列を長さ $K$ 以下の非空区間に分け、区間内をその最大値で一括上書きする。最終総和を最大にする分割を求める。

## API

`eez::daily::block_maximum_broadcast(a, limit)`

最大総和と各区間の右端（0 始まり、右端を含まない）。 負値を許す。幅上限が 0 以下なら `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\min(N,K))$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BlockMaximumBroadcast.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=block_maximum_broadcast({1,15,7,9,2,5,10},3); assert(p.sum==84);
}
~~~

## 成立する理由

最後の区間の長さを全て列挙し、伸ばすごとに区間最大値を更新する。その最大値と長さの積が末尾の寄与となり、前方は独立の最適な分割に置き換えられる。

**関連問題：** [LC1043](https://leetcode.com/problems/partition-array-for-maximum-sum/)
