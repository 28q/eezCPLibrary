---
title: 前後の許容人数を守って招ける最大の部分列を復元する
documentation_of: ../../daily/algorithm/OrderedTwoSidedQuotaGuests.hpp
---

順序のある候補者に、自分より前と後に招いてよい人数の上限がそれぞれ与えられる。全員の上限を満たす招待者数を最大化する。

## API

`eez::daily::ordered_two_sided_quota_guests(quotas)`

元の順序に並べた招待者の0始まり添字。 各組は (前の上限,後ろの上限) で、負値は無効。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、結果を除いて $O(1)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedTwoSidedQuotaGuests.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ordered_two_sided_quota_guests({ {0,1},{0,0},{1,0} }); assert((p==std::vector<int>{0,2}));
}
~~~

## 成立する理由

人数 $k$ を決めれば、次の参加者に必要な前後の人数はその順位から決まる。条件を満たす最初の候補を採用しても後ろの選択肢は減らない。任意の参加者を一人減らしても残りの条件は緩むので最適人数を二分できる。

**関連問題：** [CF1610C](https://codeforces.com/contest/1610/problem/C)
