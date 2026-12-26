---
title: 区間MEXによる一括代入で到達する最大総和を復元する
documentation_of: ../../daily/algorithm/MexOverwriteMaximumSumPlan.hpp
---

非負整数列の任意の非空区間の全要素を、操作直前の区間 MEX に置き換えられる。最終総和を最大化する具体的な操作列を求める。

## API

`eez::daily::mex_overwrite_maximum_sum_plan(a)`

最大和と実行順の0始まり半開区間。 $N\le18$。MEX は区間にない最小非負整数。元の入力値に上限はない（int の範囲）。返す手順は最短とは限らない。

**計算量：** $O(N^2+N2^N)$ 時間、手順保存 $O(2^N)$、他に $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MexOverwriteMaximumSumPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=mex_overwrite_maximum_sum_plan({1,0,1}); assert(p.score==9 && !p.operations.empty());
}
~~~

## 成立する理由

書き換えた添字の連結成分長を $L$ とすれば、その各最終値は $L$ 以下。逆に区間を一度零にそろえ、再帰的に $0,\ldots,L-1$ を並べて最後に全体を MEX で塗ると $L^2$ を達成する。未変更点とこの区間を分割 DP で選ぶ。

**関連問題：** [CF1956D](https://codeforces.com/contest/1956/problem/D)
