---
title: 消去費と残存各連続区間和の大きい方を最小にする
documentation_of: ../../daily/algorithm/BalancedBlockingCost.hpp
---

各点に消去費用と重みがある。いくつかを障壁として消し、費用合計と、消去点を跨がない連続部分の最大重み和の大きいほうを最小化する。

## API

`eez::daily::balanced_blocking_cost(weights, fees)`

最小の上限値と、達成する削除位置。 両列は同長の非負整数列。違反は `invalid_argument`。残る点が無ければ最大和 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 重み和 $W$ として時間 $O(N\log(W+2))$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BalancedBlockingCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=balanced_blocking_cost({3,4,2},{3,4,2}); assert(p.limit==4);
}
~~~

## 成立する理由

上限 $X$ を固定し、最後の削除位置ごとに費用最小値を求める。直前の削除位置は、その間の非負重み和が $X$ 以下である連続した範囲に入る。スライドする最小値を単調キューで持てば各判定は線形。終端を費用 0 の仮想削除とし、費用も $X$ 以下となる最小の上限で親を復元する。

**関連問題：** [CF1918D](https://codeforces.com/problemset/problem/1918/D)
