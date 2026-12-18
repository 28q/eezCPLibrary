---
title: 容量制約付きナップサック
documentation_of: ../../daily/dp/Knapsack.hpp
---

重さと価値を持つ品物の列と容量に対して、合計重量が容量以下になる選び方の最大価値と、品物ごとの採用個数を求める。

## API

- `eez::daily::knapsack(items, capacity, unbounded=false)`：`KnapsackItem{weight,value}` の列を渡す。既定では各品物を高々1個、`true` なら何個でも選べる。
- 結果の `value` は最大価値、`multiplicities[i]` は品物 $i$ の採用個数。

## 制約（適用条件）

- 容量 $W\geq0$、各品物の重さは正整数。範囲外の容量・重さには `invalid_argument`。空の選び方を許し、価値0以下の品物は選ばない。
- 実現可能な価値の和は符号付き64ビット整数に収まるとする。

## 計算量

品物数 $N$、容量 $W$ に対し、$N,W\ge1$ なら時間 $O(NW)$。追加領域は $O(N+W)$ 語と、復元表の $O(NW)$ ビット。
$W=0$ では $O(N)$、$N=0$ では $O(W)$ 時間。両方0のときは定数時間。

## 使用例

~~~cpp
#include "daily/dp/Knapsack.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<KnapsackItem> items{ {2, 3}, {3, 4}};
    const auto one = knapsack(items, 4);
    const auto many = knapsack(items, 4, true);
    assert(one.value == 4 && one.multiplicities[1] == 1);
    assert(many.value == 6 && many.multiplicities[0] == 2);
}
~~~
