---
title: リセット後の経過時刻列を整合させる最小訂正数（リセット回数別）
documentation_of: ../../daily/algorithm/BreakoutLogRepairs.hpp
---

各日には直近のリセット日からの経過日数が記録されている。初日は必ずリセットするとして、回数 $K$ ごとの最小訂正数をすべて求める。

## API

`eez::daily::breakout_log_repairs(records)`

添字 $K$ にちょうど $K$ 回リセットする最小訂正数。達成不能は $-1$。 -1 は未記録で自由。他の負値は `invalid_argument`。空列では答え `[0]`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^3)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BreakoutLogRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=breakout_log_repairs({0,1,0,1}); assert(p[1]==2 && p[2]==0 && p[4]==2);
}
~~~

## 成立する理由

最後のリセット日を $j$ と決めると、それ以後に要求される記録は $0,1,\ldots$ で固定される。各 $j$ ごとに終点を伸ばしながら訂正数を加算し、リセット数が一つ少ない接頭辞の最適値に足す。

**関連問題：** [USACO 2018 February Gold Taming the Herd](https://usaco.org/index.php?page=viewproblem2&cpid=815)
