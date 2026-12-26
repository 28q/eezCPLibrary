---
title: 品番と同数の後続商品が無料になる購入計画を復元する
documentation_of: ../../daily/algorithm/FruitPurchaseCoveragePlan.hpp
---

一始まりの品番 $i$ の商品を買うと、次に並ぶ $i$ 品まで無料にできる。無料対象もあえて購入できる。全品取得に必要な最小支払いと購入位置を求める。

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
