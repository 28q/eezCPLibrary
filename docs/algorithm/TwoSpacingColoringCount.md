---
title: 色ごとに異なる間隔下限で二色に分ける方法を数える
documentation_of: ../../daily/algorithm/TwoSpacingColoringCount.hpp
---

整列済みの座標をすべて二色に分ける。同じ色を選んだどの二点も、第一色なら距離 $A$ 以上、第二色なら $B$ 以上離す。可能な色列の個数を求める。

## API

`eez::daily::two_spacing_coloring_count(coordinates, gap_a, gap_b, mod)`

色列の個数を指定された正整数で割った余り。両色は区別し、片方が空でもよい。 座標と距離は `uint64_t`。同座標も許す。順序違反または非正の法は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/TwoSpacingColoringCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(two_spacing_coloring_count({0,1,2},2,2,100)==2);
}
~~~

## 成立する理由

現在点を第一色にした場合、状態には第二色の最後の点だけを残す。同色を続けられないときはこの側の状態を全消去し、色を切り替える場合は以前の第一色が十分遠い状態の接頭和を加える。もう一色も対称である。整列座標に対する境界は単調なので二本のポインタで更新できる。

**関連問題：** [AGC009C](https://atcoder.jp/contests/agc009/tasks/agc009_c)
