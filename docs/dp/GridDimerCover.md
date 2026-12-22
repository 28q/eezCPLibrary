---
title: 障害物付き格子の重み付きドミノ被覆
documentation_of: ../../daily/dp/GridDimerCover.hpp
---

## 問題

障害物付きの格子と、各配置の重みが与えられる。空きマスをドミノ、必要なら一マスの駒で被覆する方法の重み和を求める。

## API

`weighted_grid_dimer_cover<T>(grid,weight[,zero,one,state_budget]), count_domino_tilings<T>(grid[,state_budget])`

`.` は空きマス、`#` は障害物。`weight(i,j,placement)` は、左端または上端がそのマスである駒の重みを返す。
一マス駒を禁止する場合、その重みを 0 にする。通常のドミノ個数版では横置き・縦置きの重みを 1 にする。
$$H,W$$ は行・列。状態数が予算を越えると例外。幅が大きいときは、そのままの向きで処理できるか確認する。

[CSES Counting Tilings](https://cses.fi/problemset/task/2181/) は障害物なし・ドミノだけの例。

## 計算量

時間 $$O(HW2^W)$$、追加領域 $$O(2^W)$$。

## 使用例

~~~cpp
#include "daily/dp/GridDimerCover.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<std::string> board{"...","..."};
    assert(eez::daily::count_domino_tilings<long long>(board)==3);
}
~~~
