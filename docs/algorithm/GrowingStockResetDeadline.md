---
title: 増加後に一点をリセットして総量をしきい値以下にする最初の時刻
documentation_of: ../../daily/algorithm/GrowingStockResetDeadline.hpp
---

非負の初期量と毎秒の増分が各位置に与えられる。各秒に全量が増えた後、一位置を 0 にできる。総量がしきい値以下になる最少秒数を求める。

## API

`eez::daily::growing_stock_reset_deadline(items,limit)`

時刻 0 を含む最少秒数。不可能なら nullopt。 各項は {初期量,増分}。更新なしで $N$ 秒後の合計が int64_t に収まる範囲とする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/GrowingStockResetDeadline.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(growing_stock_reset_deadline({ {1,1},{2,2},{3,3} },4)==3);
}
~~~

## 成立する理由

同じ位置を複数回消すなら最後の消去だけが効く。選んだ位置を成長率の昇順に消すと削減量が最大になる。ちょうど $t$ 件を選ぶ DP を全件数について作り、増加後の総量から引いて最初の成立時刻を取る。

**関連問題：** [LC2809](https://leetcode.com/problems/minimum-time-to-make-array-sum-at-most-x/)
