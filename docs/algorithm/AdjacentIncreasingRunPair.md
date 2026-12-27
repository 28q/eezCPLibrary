---
title: 隣接する同じ長さの二つの狭義増加区間を最長化する
documentation_of: ../../daily/algorithm/AdjacentIncreasingRunPair.hpp
---

整数列から、同じ長さで互いに隣接する狭義増加な二つの連続区間を選ぶ。実現できる最大の区間長と開始位置を求める。

## API

`eez::daily::adjacent_increasing_run_pair(a)`

最適長 $k$ と左区間の開始位置。二要素に満たない場合は長さ 0。 境界で一度値が下がってもよいし、一つの長い増加列を二分してもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentIncreasingRunPair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=adjacent_increasing_run_pair({2,3,4,1,5,7}); assert(p.length==3 && p.left==0);
}
~~~

## 成立する理由

最大増加連の中だけで取る場合は長さの半分。増加連の境界をまたぐとき、左区間と右区間の一方ずつが境界に接するため二連の短い方が限界。全増加連を左から一回だけ調べる。

**関連問題：** [LC3350](https://leetcode.com/problems/adjacent-increasing-subarrays-detection-ii/)
