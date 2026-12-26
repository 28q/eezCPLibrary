---
title: 隣接した高さを全て異ならせる最小加算費用
documentation_of: ../../daily/algorithm/UnequalNeighborRaiseCosts.hpp
---

高さの列があり、位置ごとの単価でその高さを一ずつ増やせる。すべての隣接高さが異なるようにする最小費用を求める。

## API

`eez::daily::unequal_neighbor_raise_costs(height,price)`

最小費用と各点の加算量。 高さは任意の int、単価は非負。返す加算量は0,1,2のどれか。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/UnequalNeighborRaiseCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=unequal_neighbor_raise_costs({5,5,5},{2,8,3}); assert(p.cost==5);
}
~~~

## 成立する理由

一地点の両隣は高々二つの高さしか禁じない。加算量三以上の解があれば、その点だけ0,1,2のどれかに下げても制約を保ち費用は増えない。三状態の列DPで最小値と手順を得る。

**関連問題：** [CF1221D](https://codeforces.com/contest/1221/problem/D)
