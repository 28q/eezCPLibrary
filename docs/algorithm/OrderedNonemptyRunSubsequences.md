---
title: 指定した各値の非空連を順につないだ部分列を数える
documentation_of: ../../daily/algorithm/OrderedNonemptyRunSubsequences.hpp
---

整数列と相異なる値の順序が与えられる。順序中の各値を正の回数ずつ並べた形になる添字部分列の個数を求める。

## API

`eez::daily::ordered_nonempty_run_subsequences(a,order,mod=1000000007)`

指定法での個数。同じ値列でも添字集合が異なれば別。空順序は空部分列の1通り。 順序外の値は無視。法は正。

**計算量：** 順序の長さ $K$ に対し $O((N+K)\log(K+2))$ 時間、$O(K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedNonemptyRunSubsequences.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(ordered_nonempty_run_subsequences({0,1,2,2},{0,1,2})==3);
}
~~~

## 成立する理由

j 番目の連で終わる既存部分列は新しい同じ値を使うか捨てるかの2択。さらに前の連で終わる各部分列に新しい値を付けられる。初めの連だけは空部分列からも始まる。

**関連問題：** [LC1955](https://leetcode.com/problems/count-number-of-special-subsequences/)
