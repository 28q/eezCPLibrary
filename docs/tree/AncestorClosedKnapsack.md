---
title: 祖先選択制約付きナップサック
documentation_of: ../../daily/tree/AncestorClosedKnapsack.hpp
---

品物の重さ・価値と、選ぶときに必要な親の品物が与えられる。指定の総重さちょうど、または指定の上限以下で、最大価値と選んだ品物を求める。

前提のグラフは根付き森。重さは非負整数、価値は負でもよい。全ての品物は高々一度選択する。価値の中間和が符号付き64ビットを超える場合は例外。

## 問題例

機能には親となる前提機能がある。開発工数予算の下で価値を最大にする機能集合を求める。

## API

`AncestorClosedKnapsack(items, capacity)` に `PrerequisiteItem{parent,weight,value}` の列を渡す。根の親は `-1`。
- `exact_value(weight)`：ちょうど指定の重さでの最大価値を `optional<int64_t>` で返します。実現できなければ `nullopt`。
- `exact(weight)`：総重さ・最適値と、選んだ $0$ 始まりの品物番号を返します。実現できなければ `nullopt`。
- `best_at_most(capacity)`：予算以下の最適解。空集合を許し、同じ価値なら総重さが最小の解を返します。

照会で指定する重さ・容量は構築時の上限以下であること。超えれば `std::out_of_range`。

## 計算量

品物数 $N$、構築時の容量上限 $W$ として、構築時間・領域は $O(NW)$（$N=0$ または $W=0$ では $O(N+W+1)$）。
`exact_value` は $O(1)$、`exact` は $O(N)$、照会時の容量を $C$ とした `best_at_most(C)` は $O(N+C)$。前順走査で、選ばない頂点の子孫を一度に飛ばす。

```cpp
#include "daily/tree/AncestorClosedKnapsack.hpp"
int main() {
    std::vector<eez::daily::PrerequisiteItem> items={ {-1,2,1},{0,1,8},{-1,2,5} };
    eez::daily::AncestorClosedKnapsack dp(items,3);
    return !(dp.exact_value(3)==9 && dp.best_at_most(2).value==5);
}
```
