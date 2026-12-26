---
title: 区間ごとの必要稼働日数を満たす最少の起動日集合
documentation_of: ../../daily/algorithm/SharedIntervalActivation.hpp
---

$N$ 個の時刻と要求 $(l,r,k)$ が与えられる。すべての要求に対して $[l,r)$ に選ぶ時刻が $k$ 個以上になるよう、全体の選択数を最小化する。

## API

`eez::daily::shared_interval_activation(n,requirements)`

最少の起動時刻の昇順列。長さより大きな需要があれば `nullopt`。 各要素は `ActivationQuota{left,right,count}`。空区間と零需要を許す。負の需要・不正な区間は例外。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+Q)\log(N+Q))$ 時間、$O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SharedIntervalActivation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=shared_interval_activation(6,{ {2,4,1},{4,6,1},{1,6,2} }); assert(p && p->size()==2);
}
~~~

## 成立する理由

終了が早い要求から処理し、足りない稼働時刻を区間右端から追加する。最適解の未確定の採用点を右側の候補へ交換しても、処理済み要求は確定点のみで成立し、後続要求の充足を損なわない。

**関連問題：** [LC2589](https://leetcode.com/problems/minimum-time-to-complete-all-tasks/)
