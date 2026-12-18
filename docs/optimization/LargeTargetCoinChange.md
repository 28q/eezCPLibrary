---
title: 大きな金額の最少枚数硬貨分解
documentation_of: ../../daily/optimization/LargeTargetCoinChange.hpp
---

## 問題

正の額面列と金額が与えられる。各額面を何枚でも使えるとき、指定の金額を作る最少枚数と、その内訳を求める。

## API

`LargeTargetCoinChange(coins[,residue_budget,small_limit]), minimum_count(amount), representation(amount)`

額面・金額は `uint64_t`。額面は順不同で重複を除いて扱う。空の額面列や0の額面は `std::invalid_argument`。
最大公約数で割った後の最大額面を $M$、入力額面数を $C$、割った単位での小額DP上限を $L$ とする。両予算の既定値は100000。
`Optimal` は最適枚数、`Impossible` は表現不能。剰余類ごとのしきい値未満で DP の範囲外なら `OutsideBudget` を返し、不可能とは区別する。
`representation` は `summary` に枚数照会と同じ状態を格納する。`Optimal` の場合に限り、
`denomination_counts` に使った `(元の額面, 枚数)` を額面昇順で返す。金額0は `Optimal` の0枚で、内訳は空。必要な時間は最悪 \(O(C+M+L)\)。$M$ が剰余予算または `UINT32_MAX` を超えると `std::length_error`。

## 計算量

異なる額面数を $D$ とすると、構築 $O(C\log(C+1)+MD\log(M+1)+LD)$、領域 $O(M+L+C)$、枚数照会 $O(1)$。

## 使用例

~~~cpp
#include "daily/optimization/LargeTargetCoinChange.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::LargeTargetCoinChange p({1,8,10},100,50);
    const auto m=p.minimum_count(1000000002);
    assert(m.status==eez::daily::CoinChangeStatus::Optimal && m.count==100000001);
}
~~~
