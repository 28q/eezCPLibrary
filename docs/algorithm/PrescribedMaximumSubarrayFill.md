---
title: 自由な点を埋めて非空区間和の最大を指定値にする
documentation_of: ../../daily/algorithm/PrescribedMaximumSubarrayFill.hpp
---

一部の値を自由に決められる整数列が与えられる。既定の値は変えず、最大の非空区間和が指定値 $K$ とちょうど等しくなる完成列を求める。

## API

`eez::daily::prescribed_maximum_subarray_fill(a,target)`

条件を満たす完成列。存在しない場合は nullopt。 自由点は optional の空値。$-10^{18}\le K\le10^{18}$、既定値は int、出力は int64_t。空列は不能。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/PrescribedMaximumSubarrayFill.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=prescribed_maximum_subarray_fill({2,std::nullopt,3},9); assert(p && (*p)[1]==4);
}
~~~

## 成立する理由

固定値だけの区間が既に目標超過なら不能。それ以外では自由点一つの直前で取る最大接尾和と直後の最大接頭和を引いて、その点で最大和をちょうど目標にする。他の自由点は十分低い障壁とする。

**関連問題：** [CF2107C](https://codeforces.com/contest/2107/problem/C)
