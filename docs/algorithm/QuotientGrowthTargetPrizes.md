---
title: v←v+floor(v/x) の回数制約下で目標値に達する点の最大重み和
documentation_of: ../../daily/algorithm/QuotientGrowthTargetPrizes.hpp
---

全一列の一項 $v$ に $\lfloor v/x\rfloor$（$x$ は正整数）を足せる。合計予算内で、指定値と一致した位置の非負報酬和を最大化する。

## API

`eez::daily::quotient_growth_target_prizes(target,prize,budget)`

最大報酬と、各指定値を一から作る最少手数。 指定値は $1$ 以上 $10^5$ 以下の int。予算・報酬は非負の int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(B\sqrt B+NK)$ 時間、$O(B+N+K)$ 空間。$B$ は最大指定値、$K$ は予算と全最少手数和の小さい方。

## 使用例

~~~cpp
#include "daily/algorithm/QuotientGrowthTargetPrizes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=quotient_growth_target_prizes({1,3,4},{2,5,9},2); assert(p.reward==11);
}
~~~

## 成立する理由

有効な操作で値は厳密に増える。始点ごとに異なる商の範囲をまとめて距離を更新すれば、各目標の最短距離が得られる。点同士は干渉しないのでその手数を重さにした 0–1 ナップサックで十分。

**関連問題：** [CF1633D](https://codeforces.com/contest/1633/problem/D)
