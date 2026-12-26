---
title: 隣接和を固定して好きな値と一致する位置を最大化
documentation_of: ../../daily/algorithm/AdjacentSumLuckyLabels.hpp
---

全隣接対の和と有限の目標値集合から、一致位置数が最大となる元の整数列を一つ求める。

## API

`eez::daily::adjacent_sum_lucky_labels(sums, targets)`

最大一致数と、各隣接和を正しく実現する元列。 元列の長さは和の個数＋1。目標値の重複は一種類として数える。値と差の計算は 64 bit。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 異なる目標値を $M$ 個、異なる先頭候補を $D$ 個として時間 $O(NM\log(D+2)+N+T\log T)$、領域 $O(N+T+D)$（$T$ は入力目標数）。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentSumLuckyLabels.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=adjacent_sum_lucky_labels({3,3},{1,2}); assert(p.count==3);
}
~~~

## 成立する理由

先頭を $x$ とすると、全成分は交互に $x+b_i$ または $-x+b_i$ となる。各位置・各目標値に対して一致させる先頭候補はちょうど一つなので、候補を集計して最多のものを採用する。

**関連問題：** [ABC255E](https://atcoder.jp/contests/abc255/tasks/abc255_e)
