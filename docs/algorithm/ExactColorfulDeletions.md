---
title: ちょうど K 点消して隣接色の異なる最大価値列を残す
documentation_of: ../../daily/algorithm/ExactColorfulDeletions.hpp
---

各点に色と得点がある。ちょうど $K$ 点消して残りの隣接点が全て異色になるようにし、残存得点の総和を最大化する。

## API

`eez::daily::exact_colorful_deletions(items, k)`

最大残存得点、または `nullopt`。全削除の得点は 0。 色・得点は任意の int。$K<0$ は `invalid_argument`、$K>N$ は実現不能。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N(K+1))$、領域 $O(K+1)$。

## 使用例

~~~cpp
#include "daily/algorithm/ExactColorfulDeletions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(exact_colorful_deletions({ {1,4},{1,20},{2,3} },1)==23);
}
~~~

## 成立する理由

削除済み個数ごとに、末尾色が異なる上位二つの得点だけを持つ。次点を残す場合に除外される末尾色は一種類だけなので、この二つで最良遷移を失わない。消す場合は直前の層をそのまま持ち越し、同色の同一状態は大きい得点に集約する。

**関連問題：** [ABC345E](https://atcoder.jp/contests/abc345/tasks/abc345_e)
