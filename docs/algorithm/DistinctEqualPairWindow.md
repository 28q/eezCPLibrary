---
title: 各値が等しい二個組だけに一回ずつ現れる最長区間を残す
documentation_of: ../../daily/algorithm/DistinctEqualPairWindow.hpp
---

両端を好きな個数ずつ削り、残る列を「同じ値 2 個ずつの組からなり、各値の組は一度だけ」の形にする。残せる最長区間を求める。

## API

`eez::daily::distinct_equal_pair_window(a)`

0 始まり半開区間。最長が複数なら最も左のもの、有効な非空区間がないなら `[0,0)`。 任意の int の列を受け付ける。偶数開始・奇数開始の両方が対象。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctEqualPairWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto w=distinct_equal_pair_window({9,1,1,2,2,1,1}); assert(w.first==1 && w.second==5);
}
~~~

## 成立する理由

区間左端の偶奇を固定すると、元列をずらさず二個ずつ読むことができる。二個が異なる組なら窓をリセットし、同じなら直前の同値組を除くまで左端を進める。各右端で合法な最長窓が得られる。

**関連問題：** [ABC381D](https://atcoder.jp/contests/abc381/tasks/abc381_d)
