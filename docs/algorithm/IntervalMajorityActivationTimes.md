---
title: 各区間で過半数の位置が初めて有効になる時点
documentation_of: ../../daily/algorithm/IntervalMajorityActivationTimes.hpp
---

無効な点を順に有効にする操作が与えられる。各半開区間に対し、厳密な過半数が初めて有効になる操作番号を求める。

## API

`eez::daily::interval_majority_activation_times(n,events,ranges)`

1 始まりの操作番号。到達しない区間・空区間は -1。 点番号は 0 始まり。同じ点の再活性化は何も変えない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log N+T)$ 時間、$O(N\log N+Q)$ 空間。$T$ は操作数、$Q$ は区間数。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalMajorityActivationTimes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((interval_majority_activation_times(4,{1,1,3,0},{ {0,4},{1,4},{2,3} })==std::vector<int>{4,3,-1}));
}
~~~

## 成立する理由

各点の初回時刻を並べると、区間の過半数がそろう時刻は、小さい方から過半数個目の値である。未活性を番兵にし Wavelet Matrix の区間順位照会で取り出す。

**関連問題：** [CF1843E](https://codeforces.com/contest/1843/problem/E)
