---
title: 両側の和の下限を守って全列を単点へ分割する
documentation_of: ../../daily/algorithm/ValidSumSplitTree.hpp
---

非負の列を二つの非空区間に分割する操作を繰り返す。各操作の子は一点か、総和が $M$ 以上でなければならない。全列を一点ずつにできるか求める。

## API

`eez::daily::valid_sum_split_tree(a,threshold)`

可能なら分割順 `left,middle,right`（半開）、不可能なら `nullopt`。 空列と一点は空の手順。長さ2はすぐに分割可。負の要素は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ValidSumSplitTree.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=valid_sum_split_tree({2,2,1},4);
    assert(x && x->size()==2 && !valid_sum_split_tree({2,1,2},4));
}
~~~

## 成立する理由

長さ3以上なら分割木の最深の内部節点は長さ2で、根以外にあるためその和は閾値以上。逆にそのような隣接対があれば、対を含む側を残して端から一点ずつ剥がせる。値が非負なので対を含む区間の和は下限を割らない。

**関連問題：** [LC2811](https://leetcode.com/problems/check-if-it-is-possible-to-split-array/)
