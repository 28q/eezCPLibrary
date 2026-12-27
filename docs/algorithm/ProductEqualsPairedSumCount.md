---
title: 組の第一成分の積が第二成分の和になるペア数
documentation_of: ../../daily/algorithm/ProductEqualsPairedSumCount.hpp
---

正整数の組列 $(a_i,b_i)$ に対して、$i<j$ かつ $a_i a_j=b_i+b_j$ を満たす添字対の総数を求める。

## API

`eez::daily::product_equals_paired_sum_count(pairs)`

添字ペアの個数を int64_t で返す。$b_i=i+1$ とすれば Pleasant Pairs も扱える。 第二成分は 1 以上 $N$ 以下。第一成分は任意の正の int。等しい組の出現も別の添字として数える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\sqrt N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ProductEqualsPairedSumCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(product_equals_paired_sum_count({ {1,1},{3,2},{2,1} })==2);
}
~~~

## 成立する理由

右辺が $2N$ 以下なので小さい方の第一成分 $x$ は $\sqrt{2N}$ 以下。$x$ を固定して第二成分の個数を記録し、もう一方の $a_j x-b_j$ を一回照会する。同じ $x$ の組は過去の添字だけを数える。

**関連問題：** [CF1830B](https://codeforces.com/contest/1830/problem/B)
