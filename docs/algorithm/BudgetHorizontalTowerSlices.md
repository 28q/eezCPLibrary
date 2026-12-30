---
title: 1回の総減算量制限付きの全列 chmin による最小等値化回数
documentation_of: ../../daily/algorithm/BudgetHorizontalTowerSlices.hpp
---

各操作で高さ $h$ を選び、これを超える全ての塔を $h$ に切り下げる。一操作で削除できる総量に上限があるとき、全てを同じ高さにする最少回数を求める。

## API

`eez::daily::budget_horizontal_tower_slices(a,cap)`

最少操作数。許される切り下げが足りなければ nullopt。 高さは任意の int、容量は非負 int64_t。初期高さの幅に比例する配列を作らない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BudgetHorizontalTowerSlices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(budget_horizontal_tower_slices({1,4,4},3)==3);
}
~~~

## 成立する理由

最も低い塔より下まで削る必要はない。上から順に、一段を除く費用はその段に存在する塔数で決まる。順番固定の段を一操作の容量いっぱいまで詰めるのが最適。同じ本数の段は商で一括して数える。

**関連問題：** [CF1065C](https://codeforces.com/contest/1065/problem/C)
