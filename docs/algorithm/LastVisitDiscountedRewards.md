---
title: 経過日数で価値が下がる催しを高々 K 回選ぶ
documentation_of: ../../daily/algorithm/LastVisitDiscountedRewards.hpp
---

日に一つの催しがあり、参加価値は基礎点から前回参加後の経過日数と係数 $D$ の積を引いた値。初日は時刻一、初期の参加時刻は零として最高得点を求める。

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
