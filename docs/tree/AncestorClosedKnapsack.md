---
title: 祖先選択制約付きナップサック
documentation_of: ../../daily/tree/AncestorClosedKnapsack.hpp
---

品物の重さ・価値と、選ぶときに必要な親の品物が与えられる。指定の総重さちょうど、または指定の上限以下で、最大価値と選んだ品物を求める。

前提のグラフは根付き森。重さは非負整数、価値は負でもよい。全ての品物は高々一度選択する。構築中に評価した候補の価値和が符号付き64ビットに収まらなければ `std::overflow_error`。その候補が照会の最適解になる必要はない。

## 問題例

根付き木上の重み・価値付き頂点に対し、選んだ頂点の全祖先を含む部分集合で、容量以下の最大価値を求める。

## API

`AncestorClosedKnapsack(items, capacity)` に `PrerequisiteItem{parent,weight,value}` の列を渡す。根の親は `-1`。
- `exact_value(weight)`：ちょうど指定の重さでの最大価値を `optional<int64_t>` で返します。実現できなければ `nullopt`。
- `exact(weight)`：総重さ・最適値と、選んだ $0$ 始まりの品物番号を返します。実現できなければ `nullopt`。品物番号の列は選択した品物の前順で、昇順とは限らない。
- `best_at_most(capacity)`：予算以下の最適解。空集合を許し、同じ価値なら総重さが最小の解を返します。

照会で指定する重さ・容量は構築時の上限以下であること。超えれば `std::out_of_range`。構築時に親番号の範囲外は `std::out_of_range`、親の閉路は `std::invalid_argument`、表の大きさの上限超過は `std::length_error`。

## 計算量

品物数 $N$、構築時の容量上限 $W$ として、構築時間・領域は $O(NW)$。品物なしなら容量軸だけで $O(W)$、容量 $0$ なら容量軸が1要素となり $O(N)$。両方 $0$ なら定数。
`exact_value` は $O(1)$、`exact` は $O(N)$、照会時の容量を $C$ とした `best_at_most(C)` は $O(N+C)$。品物も照会容量も $0$ なら復元・照会は定数時間。前順走査で、選ばない頂点の子孫を一度に飛ばす。

```cpp
#include "daily/tree/AncestorClosedKnapsack.hpp"
int main() {
    std::vector<eez::daily::PrerequisiteItem> items={ {-1,2,1},{0,1,8},{-1,2,5} };
    eez::daily::AncestorClosedKnapsack dp(items,3);
    return !(dp.exact_value(3)==9 && dp.best_at_most(2).value==5);
}
```
