---
title: 個数上限付きナップサック
documentation_of: ../../daily/dp/BoundedKnapsack.hpp
---

重さ・価値・個数上限を持つ品物の列と最大容量に対して、各容量以下で得られる最大価値の表を求める。

## API

- `eez::daily::bounded_knapsack(items, capacity)`：品物を `BoundedKnapsackItem{weight,count,value}` で与える。返り値の長さは $W+1$。添字 $c$ には合計重量が $c$ 以下の選び方の最大価値を格納する。空の選び方を許す。
- 重さ $0$ の品物も扱う。価値が正なら個数上限まで採用し、それ以外は選ばない。選択個数の復元はしない。

## 制約（適用条件）

- 重さ・個数上限・最大容量 $W$ は非負整数。価値は負でもよい。実現可能な価値の和は符号付き64ビットに収まること。容量・重さ・個数上限が負なら `invalid_argument`。

## 計算量

$N,W\geq1$ で時間 $O(NW)$、空間 $O(W)$。$W=0$ では品物を1回走査、$N=0$ では長さ $W+1$ のゼロ列のみ構築。

## 使用例

~~~cpp
#include "daily/dp/BoundedKnapsack.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<BoundedKnapsackItem> items{ {0, 2, 5}, {2, 1, 7}};
    assert((bounded_knapsack(items, 4) == std::vector<long long>{10, 10, 17, 17, 17}));
}
~~~
