---
title: 全連続区間の相異数を小さい順に選ぶ
documentation_of: ../../daily/algorithm/SubarrayDistinctCountOrder.hpp
---

整数列の各非空区間に含まれる相異なる値の個数を並べる。しきい値以下の区間数、および小さい順で指定順位の相異数を求める。

## API

`eez::daily::SubarrayDistinctCountOrder(a)`

count_at_most(k) は件数、kth(rank) は 1 始まり順位に対応する相異数。 範囲外の順位は nullopt。中央値（偶数なら小さい方）の順位は $(M+1)/2$ の整数除算で、$M=N(N+1)/2$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、件数 $O(N)$、順位 $O(N\log(D+1))$、空間 $O(N)$。$D$ は全体の相異数。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayDistinctCountOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    SubarrayDistinctCountOrder q({1,2,1}); assert(q.count_at_most(1)==3 && q.kth(4)==2);
}
~~~

## 成立する理由

相異数が上限以下の左端は、固定右端について連続した接尾部になる。両端を単調に進めて件数を求め、その件数が指定順位に届く最小の上限を探す。

**関連問題：** [LC3134](https://leetcode.com/problems/find-the-median-of-the-uniqueness-array/)
