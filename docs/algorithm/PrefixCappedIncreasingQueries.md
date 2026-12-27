---
title: 接頭辞と値上限ごとの最長増加部分列
documentation_of: ../../daily/algorithm/PrefixCappedIncreasingQueries.hpp
---

整数列と複数の問い合わせ $(r,x)$ が与えられる。長さ $r$ の接頭辞から、値が $x$ 以下の項だけを選ぶ狭義増加部分列の最大長を求める。

## API

`eez::daily::prefix_capped_increasing_queries(a,queries)`

問い合わせ順の長さを返す。許される項がなければ 0。 $r$ は 0 以上 $N$ 以下。値と上限は任意の int。厳密増加なので同値は続けない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log N)$ 時間、$O(N+Q)$ 空間（空の列の照会は $O(Q)$）。

## 使用例

~~~cpp
#include "daily/algorithm/PrefixCappedIncreasingQueries.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((prefix_capped_increasing_queries({3,1,4,2},{ {2,2},{4,2} })==std::vector<int>{1,2}));
}
~~~

## 成立する理由

各長さで実現できる最小末尾値を patience sorting で保つ。末尾値は長さとともに単調増加であり、増加列では末尾が上限以下なら他の全項も上限以下。問い合わせを接頭辞長でバケット分けすれば、その場の上限探索で答えられる。

**関連問題：** [ABC393F](https://atcoder.jp/contests/abc393/tasks/abc393_f)
