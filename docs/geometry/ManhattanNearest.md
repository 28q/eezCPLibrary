---
title: マンハッタン距離の一括最近点
documentation_of: ../../daily/geometry/ManhattanNearest.hpp
---

候補点列と問い合わせ点列に対して、各問い合わせ点とのマンハッタン距離が最小の候補点と、その距離を求める。

## API

- `eez::daily::manhattan_nearest(sites,queries)`：問い合わせ順の `optional<ManhattanNeighbor>` の列。
  `id` は `sites` の0始まり添字。`distance` は $|x-x_q|+|y-y_q|$ の最小値。同距離なら最小の `id`。
- 候補点が空ならすべて `nullopt`、問い合わせが空なら結果も空。候補点の索引を保持するAPIではなく、各呼び出しで候補と問い合わせを一括処理する。

両方とも `IntPoint` の列。重複点は元の添字で区別する。各座標は $[-10^9,10^9]$ で、範囲の検査はしない。距離は `int64_t`。

点数 $N>0$、問い合わせ数 $Q>0$ に対し、時間 $O((N+Q)\log(N+Q))$、追加領域 $O(N+Q)$。$Q=0$ なら定数時間、$N=0$ なら結果の確保に $O(Q)$ 時間・領域。
座標の符号を変えた4方向の走査で、問い合わせ点の左下にある点の $x+y$ の最大値を求める。

## 使用例

~~~cpp
#include "daily/geometry/ManhattanNearest.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint sites[]{ {-1, 0}, {1, 0}, {-1, 0}};
    const IntPoint queries[]{ {0, 0}, {1, 0}};
    const auto res = manhattan_nearest(sites, queries);
    assert(res[0] && res[0]->id == 0 && res[0]->distance == 1);
    assert(res[1] && res[1]->id == 1 && res[1]->distance == 0);
}
~~~
