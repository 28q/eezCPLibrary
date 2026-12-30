---
title: 位置 i から一様に 0,…,A[i] 進む確率過程の期待到達回数
documentation_of: ../../daily/algorithm/SelfLoopDieBoardExpectations.hpp
---

位置 i から 0,…,A[i] の整数だけ等確率で右へ進む。終点を超えない前進過程で、各開始位置から終点に到達するまでの期待操作回数を求める。

## API

`eez::daily::self_loop_die_board_expectations(max_step)`

各開始位置の期待値を法 998244353 で返す。空のルール列は終点一つだけ。 $1\le A_i\le N-1-i$。位置数 $N<998244353$。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/SelfLoopDieBoardExpectations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=self_loop_die_board_expectations({1,1}); assert((q==std::vector<int>{4,2,0}));
}
~~~

## 成立する理由

0 の出目による自己遷移を左辺に移すと、分母は $A_i$、分子は $A_i+1$ と後続状態の和になる。後ろから累積和を持てばその和は定数時間で求められる。

**関連問題：** [ABC263E](https://atcoder.jp/contests/abc263/tasks/abc263_e)
