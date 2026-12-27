---
title: しきい値付き贈り物列の結果を初期値ごとに求める
documentation_of: ../../daily/algorithm/ThresholdGiftMoodBatch.hpp
---

各操作は、現在値がしきい値以下なら指定量を足し、超えていれば指定量を引いて 0 で打ち止める。公開された初期値の列に対し全操作の終値を求める。

## API

`eez::daily::threshold_gift_mood_batch(gifts,initial)`

大きな開始値を前半の連続減算と小さい値の後半遷移に分けて一括評価する。 贈り物は {しきい値,増分,減分} の非負 int。初期値は非負 int64_t。$U=\max(P_i+A_i)$ の実装上限は 200 万。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NU+Q\log N+N+Q)$ 時間、$O(N+Q+U)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThresholdGiftMoodBatch.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=threshold_gift_mood_batch({ {3,2,1},{3,2,1} },{0,3,10}); assert((q==std::vector<std::int64_t>{4,4,8}));
}
~~~

## 成立する理由

現在値が $U$ を超えている間は減算だけである。減少量の累積和から初めて小範囲に入る地点を求め、そこからは値が $[0,U]$ を出ない。末尾から遷移表を一行ずつ作り、その地点の質問だけを解決する。

**関連問題：** [ABC417D](https://atcoder.jp/contests/abc417/tasks/abc417_d)
