---
title: 隣接和への併合で得られる異なる結果列を数える
documentation_of: ../../daily/algorithm/DistinctAdjacentSumOutcomes.hpp
---

整数列の隣接する二要素をその和に置き換える操作を任意回行う。操作順ではなく、結果に残る整数列の種類数を求める。

## API

`eez::daily::distinct_adjacent_sum_outcomes(a,mod)`

指定した正の法で結果列の個数を返す。空列の結果は空列の一通り。 値 0 や負値を許す。異なる区切りでも区間和が同じ列になれば一つに数える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctAdjacentSumOutcomes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(distinct_adjacent_sum_outcomes({1,0,-1},100)==3);
}
~~~

## 成立する理由

結果列は連続ブロックの和である。最終総和を除く結果の累積和は、元の内部境界の累積和から選んだ部分列に一致する。元の累積和が重複するときの二重計上は、その値の前回追加分を引いて除く。

**関連問題：** [ABC230F](https://atcoder.jp/contests/abc230/tasks/abc230_f)
