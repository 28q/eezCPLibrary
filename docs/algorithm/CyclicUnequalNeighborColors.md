---
title: 円周で値が異なる隣人を異色にする最少彩色
documentation_of: ../../daily/algorithm/CyclicUnequalNeighborColors.hpp
---

円周上のラベル列を彩色し、隣接ラベルが異なる箇所の両端だけに異色を要求する。使う色数を最小化し、実際の彩色を求める。

## API

`eez::daily::cyclic_unequal_neighbor_colors(a)`

最少色数と 0 始まりの色番号列。元ラベルが同じ隣人を異色にしてもよい。 元ラベルは任意の int。空列は 0 色、一点では 1 色。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicUnequalNeighborColors.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=cyclic_unequal_neighbor_colors({3,1,2}); assert(q.count==3);
}
~~~

## 成立する理由

制約辺がなければ 1 色。偶数長の全周は交互に塗れる。奇数長でも同ラベルの辺を一つ切れれば残る道を 2 色で塗れる。どの辺にも制約がある奇数閉路だけが 3 色を要する。

**関連問題：** [CF1328D](https://codeforces.com/contest/1328/problem/D)
