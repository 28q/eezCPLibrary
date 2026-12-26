---
title: 両隣の値の合計が耐量を超える点を同時消去
documentation_of: ../../daily/algorithm/ParallelNeighborThresholdErasure.hpp
---

各点に隣へ与える重みと自身の耐量がある。各ラウンド開始時、左右の現存する最近点の重み和が耐量を超えた点を同時に全て消す。消去順と最後の生存点を求める。

## API

`eez::daily::parallel_neighbor_threshold_erasure(weight, tolerance)`

各ラウンドに消えた元添字の集合と生存した元添字。ラウンド内は順不同、空ラウンドは記録しない。 左右端の無い隣は寄与 0。重みと耐量は非負で長さは同じ。違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ParallelNeighborThresholdErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=parallel_neighbor_threshold_erasure({2,4,1},{3,4,2}); assert(x.rounds.size()==1 && x.survivors==std::vector<int>({1}));
}
~~~

## 成立する理由

消去対象は更新前の隣接リンクで全て決めてから外す。次の判定が変化し得るのは、外した点の生存隣接点だけ。一点の削除が追加する候補は高々二個であり、ラウンド内で重複を除けば全体線形となる。

**関連問題：** [CF1922D](https://codeforces.com/problemset/problem/1922/D)
