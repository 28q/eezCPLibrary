---
title: 四つの区間和の最大値と最小値の差を最小にする
documentation_of: ../../daily/algorithm/FourBlockSumSpread.hpp
---

正整数列を四つの空でない連続区間に切る。四つの区間和の最大値と最小値の差が最小になる三つの切断位置を求める。

## API

`eez::daily::four_block_sum_spread(a)`

最小差と三つの切断端を返す。四区間を作れなければ nullopt。 値は正の int。切断端は半開区間を区切る添字。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FourBlockSumSpread.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=four_block_sum_spread({2,1,3,3,3}); assert(q && q->spread==0);
}
~~~

## 成立する理由

真ん中の境界を固定すると、左二つの和を互いに近づけても全体の最小は下がらず、最大は上がらない。右二つも独立に同じことがいえる。累積和の単調性から、各半分で中央の和に最も近い二候補だけを比べればよい。

**関連問題：** [ABC102D](https://atcoder.jp/contests/abc102/tasks/arc100_b)
