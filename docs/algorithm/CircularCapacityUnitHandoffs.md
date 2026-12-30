---
title: 容量付き円環の方向指定単位移送の反復後の総量
documentation_of: ../../daily/algorithm/CircularCapacityUnitHandoffs.hpp
---

## 問題

容量まで満たされた容器が円環上に並ぶ。各容器は毎分、空でなければ指定した隣へ一単位を同時に送り、受取後の容量超過分は失われる。指定時間後の全残量を求める。

## API

`remaining(capacity, direction, minutes)`。容量は正の `uint32_t`、方向は各点で `L` または `R`。空の環も可。`minutes` は `uint64_t`。

## 計算量

容器数を $N$ として時間 $O(N)$、補助空間 $O(1)$。時間刻みシミュレーションはしない。

## なぜ正しいか

全員の向きが同じなら減らない。向きが混在すると、$R,L$ と向かい合う二点は毎分一単位を互いに交換する。その対へ流れ込む同方向の鎖は、対の端を除く初期在庫一単位につき一分、端で余剰を一単位ずつ生む。端に隣接する容器から順に空になるのではなく、供給のない上流端から在庫が尽きるため、途中に空白時間はない。同一方向の各極大列で、対の端以外の容量和と経過時間の小さい方を失う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularCapacityUnitHandoffs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,1,1};assert(CircularCapacityUnitHandoffs::remaining(a,"RRL",1)==2);
}
~~~
{% endraw %}
