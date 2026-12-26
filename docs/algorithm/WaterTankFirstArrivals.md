---
title: 左端から注水したとき各仕切りを初めて越える時刻
documentation_of: ../../daily/algorithm/WaterTankFirstArrivals.hpp
---

空の水槽を高さ $H_i$ の板で区切り、左端へ毎回一単位注ぐ。左から順に、左水位が右水位と板高の両方を超えたら一単位を右へ送る。各区画に初めて水が届く回を求める。

## API

`eez::daily::water_tank_first_arrivals(h)`

各板を越える最初の回数。 板高は非負整数。空なら空列。出力は `int64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/WaterTankFirstArrivals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=water_tank_first_arrivals({3,1,4,1,5}); assert((v==std::vector<std::int64_t>{4,5,13,14,26}));
}
~~~

## 成立する理由

板 $i$ を越す直前に左側の各区画 $j$ に残る量は、そこから $i$ までの板高の最大値になる。これらが満ちるまで右へ到達せず、次の一滴が初到達する。末尾最大値の等しい区画数を単調スタックでまとめ、一枚を一度だけ積み下ろしする。

**関連問題：** [ABC359E](https://atcoder.jp/contests/abc359/tasks/abc359_e)
