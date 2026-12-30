---
title: 前回選択時刻との差を減点とする高々 K 点選択の最大重み和
documentation_of: ../../daily/algorithm/LastVisitDiscountedRewards.hpp
---

時刻 t の基礎重み A[t] から、直前の選択時刻との差に D を掛けた値を減算する。初期の選択時刻は0とし、高々 K 個の時刻を選ぶ総重みの最大値を求める。

## API

`eez::daily::last_visit_discounted_rewards(scores,k,d)`

最大得点と参加した日の添字列（0始まり）。 上限と減点係数は非負。参加なしで零点を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(K+2))$ 時間、$O(K+1)$ 追加空間。

## 使用例

~~~cpp
#include "daily/algorithm/LastVisitDiscountedRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=last_visit_discounted_rewards({3,2,5,4,6},2,2); assert(p.score==2);
}
~~~

## 成立する理由

減点は前回日との差を取るので、合計が最後の参加日と $D$ の積になる。締切を順に伸ばし、それ以前の正の価値の上位 $K$ 個を保つ。最適な締切で選ばれた最後の催しが早ければそこで終えても劣らない。

**関連問題：** [CF1862E](https://codeforces.com/contest/1862/problem/E)
