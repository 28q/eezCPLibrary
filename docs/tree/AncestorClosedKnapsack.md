---
title: 祖先選択制約付きナップサック
documentation_of: ../../daily/tree/AncestorClosedKnapsack.hpp
---

親のある品物はその親を同時に選ぶという制約の下で、指定の総重さに対する最大価値と選んだ品物を求める。

前提のグラフは根付き森。重さは非負整数、価値は負でもよい。全ての品物は高々一度選択する。価値の中間和が符号付き64ビットを超える場合は例外。

## 問題例

機能には親となる前提機能がある。開発工数予算の下で価値を最大にする機能集合を求める。

## API

`AncestorClosedKnapsack(items, capacity)` に `PrerequisiteItem{parent,weight,value}` の列を渡す。根の親は `-1`。
- `exact_value(weight)`: ちょうど指定の重さでの最大価値。
- `exact(weight)`: 同じ最適値と、選択した入力品物番号。到達不能なら `nullopt`。
- `best_at_most(capacity)`: 予算以下の最適解。空集合を許す。

## 計算量

品物数 $N$、構築時の容量上限 $W$ として、時間・領域 $O((N+1)(W+1))$。価値のみの照会は $O(1)$、復元は $O(N)$、容量以下の最適解は $O(N+W)$。前順走査で、選ばない頂点の子孫を一度に飛ばす。

```cpp
#include "daily/tree/AncestorClosedKnapsack.hpp"
int main() {
    std::vector<eez::daily::PrerequisiteItem> items={ {-1,2,1},{0,1,8},{-1,2,5} };
    eez::daily::AncestorClosedKnapsack dp(items,3);
    return !(dp.exact_value(3)==9 && dp.best_at_most(2).value==5);
}
```
