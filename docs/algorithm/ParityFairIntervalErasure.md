---
title: 区間を消した後の偶数位置和と奇数位置和が等しくなる削り方
documentation_of: ../../daily/algorithm/ParityFairIntervalErasure.hpp
---

符号付き整数列から非空の連続区間を一つ削り、残りを詰め直す。偶数位置と奇数位置の和が等しくなる削除区間を数える。

## API

`eez::daily::parity_fair_interval_erasure(a)`

全削除区間の個数、一要素削除に限った個数、最短の削除区間の一例。 削除後が空でも両方の和は零で成立する。入力が空なら個数零・最短区間なし。端点は半開。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ParityFairIntervalErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=parity_fair_interval_erasure({2,1,6,4}); assert(p.single_count==1 && p.shortest==std::make_optional(std::pair(1,2)));
}
~~~

## 成立する理由

交代符号の累積和を $S_i$ とする。$[l,r)$ を消すと右側の符号は長さの偶奇で変わるため、条件は $S_l+(-1)^{r-l}(S_N-S_r)=0$。右端を動かし、左端の偶奇別に必要な累積和の個数と最新位置を引く。

**関連問題：** [LC1664](https://leetcode.com/problems/ways-to-make-a-fair-array/)
