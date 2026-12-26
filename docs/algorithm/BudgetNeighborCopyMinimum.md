---
title: 隣の値をコピーする予算内で列の総和を最小化する
documentation_of: ../../daily/algorithm/BudgetNeighborCopyMinimum.hpp
---

整数列に対し、隣り合うどちらかの値をもう一方へコピーできる。高々 $K$ 回の操作後の最小総和を求める。

## API

`eez::daily::budget_neighbor_copy_minimum(a,k)`

最小総和（`int64_t`）。 負の値も使用可能。負の予算は `invalid_argument`。予算が大きい場合にはDPの資源に注意。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $K=0$ は $O(N)$ 時間・$O(1)$ 空間。$1\le K<N-1$ なら $O(NK^2)$ 時間・$O(K^2)$ 空間。$K\ge N-1$ なら $O(N)$ 時間・$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BudgetNeighborCopyMinimum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(budget_neighbor_copy_minimum({3,1,2},1)==4);
}
~~~

## 成立する理由

操作で使った隣接辺の連結成分は連続区間となる。その成分内で到達する値は元の最小値を下回らず、長さ $s$ の成分は少なくとも $s-1$ 回の操作を使用する。逆に最小値を左右へコピーすればこの回数で下限を達成できる。したがって末尾区間の長さと使った予算を列挙する接頭辞DPで十分。

**関連問題：** [CF1969C](https://codeforces.com/problemset/problem/1969/C)
