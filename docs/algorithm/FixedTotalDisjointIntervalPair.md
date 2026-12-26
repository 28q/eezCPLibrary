---
title: 合計長が指定値の非交差区間二本を最安で選ぶ
documentation_of: ../../daily/algorithm/FixedTotalDisjointIntervalPair.hpp
---

開始・終了・費用のある複数の区間から、重ならず長さの和が指定値となるちょうど二本を選び、総費用を最小化する。

## API

`eez::daily::fixed_total_disjoint_interval_pair(offers,length)`

最少総費用と、左・右に採用した元の区間番号。存在しなければ nullopt。 区間は非空半開で、接点共有は可。端点・費用は int、合計長は int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FixedTotalDisjointIntervalPair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=fixed_total_disjoint_interval_pair({ {0,2,3},{2,5,4},{4,7,8} },5); assert(p && p->cost==7);
}
~~~

## 成立する理由

右区間を開始位置順に走査する。既に終了した全区間を長さ別の最安費用に追加すれば、現在の長さに足りない長さだけを引いて最良ペアがわかる。

**関連問題：** [CF822C](https://codeforces.com/contest/822/problem/C)
