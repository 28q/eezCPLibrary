---
title: 位置 i の選択で後続 i 個まで取得できる最小選択費用
documentation_of: ../../daily/algorithm/FruitPurchaseCoveragePlan.hpp
---

各位置 i（1始まり）に選択費用がある。i を選ぶと i 自身と次の i 個までを取得でき、既に取得した点も選択できる。全点を取得する最小選択費用と選択位置を求める。

## API

`eez::daily::fruit_purchase_coverage_plan(prices)`

最小費用と、実際に代金を支払う0始まり添字。 価格は非負。割引の併用で費用が負になることはない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/FruitPurchaseCoveragePlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=fruit_purchase_coverage_plan({26,18,6,12,49,7,45,45}); assert(p.cost==39);
}
~~~

## 成立する理由

$i$ 番を買った後の次の購入先は $i+1$ 番から $2i+1$ 番まで。追加購入が要らなくなる終端を費用零とし、後ろから範囲最小値を更新する。窓が左にだけ動くので単調両端キューで最安の添字を保持できる。

**関連問題：** [LC2944](https://leetcode.com/problems/minimum-number-of-coins-for-fruits/)
