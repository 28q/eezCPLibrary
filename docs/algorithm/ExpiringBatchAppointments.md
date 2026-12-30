---
title: 指定時刻の列を最大待ち時間・有効期間・個数制限で分割する最小群数
documentation_of: ../../daily/algorithm/ExpiringBatchAppointments.hpp
---

到着時刻の昇順列がある。各人は到着後 $W$ まで待て、一バッチは開封後 $D$ まで、最大 $K$ 人に利用できる。全員を処理する最少のバッチ数を求める。

## API

`eez::daily::expiring_batch_appointments(arrivals,capacity,lifetime,wait)`

各バッチに割り当てる連続した到着位置と開封時刻。 到着時刻は符号付き int。待ち時間・有効期間は非負、容量は正。区間は半開で、有効期限は両端含み。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、出力 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ExpiringBatchAppointments.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=expiring_batch_appointments({0,2,4,12},3,3,1); assert(p.size()==2 && p[0].right==3 && p[0].opened==1);
}
~~~

## 成立する理由

最初の未処理者の締切まで開封を遅らせると、その人を外さず将来の利用可能期間が最大になる。容量まで早い順に入れても、後のバッチに予定された早い人と交換して処理可能性を損なわない。

**関連問題：** [CF1804B](https://codeforces.com/contest/1804/problem/B)
