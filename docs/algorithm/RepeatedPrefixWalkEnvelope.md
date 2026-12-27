---
title: 各接頭辞を順にたどる歩行の最小・最大座標を求める
documentation_of: ../../daily/algorithm/RepeatedPrefixWalkEnvelope.hpp
---

整数の変位列が与えられる。長さ $1,2,\ldots,N$ の各接頭辞を順に、直前の終点から実行する。全行程の最小座標・最大座標・終点を求める。

## API

`eez::daily::repeated_prefix_walk_envelope(steps)`

開始位置 0 を含む三つの座標を、全行程を展開せずに返す。 途中の座標が int64_t の範囲外なら overflow_error。空列の三座標は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedPrefixWalkEnvelope.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=repeated_prefix_walk_envelope({2,-1,-2}); assert(q.high==5 && q.final==2);
}
~~~

## 成立する理由

その回の部分歩行の最小・最大変位は元列の累積和の最小・最大値である。これを回の開始座標に足し、次の開始座標はその接頭辞の合計だけ移す。

**関連問題：** [ABC182D](https://atcoder.jp/contests/abc182/tasks/abc182_d)
