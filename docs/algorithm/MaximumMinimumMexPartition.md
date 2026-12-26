---
title: 全ブロックの MEX の最小値を最大にする分割
documentation_of: ../../daily/algorithm/MaximumMinimumMexPartition.hpp
---

整数列を指定数 $K$ 個の非空な連続区間に分ける。どの区間にも現れない最小の非負整数を区間の MEX として、その最小値を最大化する。

## API

`eez::daily::maximum_minimum_mex_partition(a,k)`

最適な最小 MEX と各区間の半開右端。分割不能なら nullopt。 負値と重複は許す。$K$ は正。元要素より多くの区間には分けられない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(N/K+2))$ 時間、$O(N/K+K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumMinimumMexPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=maximum_minimum_mex_partition({0,1,2,0,1},2); assert(p && p->mex==2 && p->ends.back()==5);
}
~~~

## 成立する理由

MEX が少なくとも $x$ である条件は $0$ から $x-1$ がすべてあること。早く満たした時点で切ると将来に最も多く要素が残り、作れる区間数が最大になる。余った末尾は最終区間に合わせてよい。

**関連問題：** [CF2093E](https://codeforces.com/contest/2093/problem/E)
