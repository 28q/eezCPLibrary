---
title: 発生時刻付き要素を処理間隔・個数上限付きで処理する総待ち時間最小化
documentation_of: ../../daily/algorithm/CooldownBatchShippingWait.hpp
---

発注時刻が昇順の注文列が与えられる。一度に最大 $K$ 件を発送し、次の発送まで最低 $X$ 時間待つ。総待ち時間の最小値を求める。

## API

`eez::daily::cooldown_batch_shipping_wait(arrivals,k,gap)`

最小総待ち時間を int64_t で返す。発送時刻は注文到着時刻より遅くてもよい。 $K>0$、$X\ge0$、到着時刻は $[-10^{12},10^{12}]$ の 64 bit 整数とし、昇順・同時到着を許す。厳密な時刻 DP の実装範囲は $N\le250$（超過は length_error）。

**計算量：** 候補時刻数を $D=O(N^2)$ として $O(ND+N^2\log N)$ 時間、$O(ND)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CooldownBatchShippingWait.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(cooldown_batch_shipping_wait({1,2,4},2,3)==2);
}
~~~

## 成立する理由

同じ発送日に割り当てる注文は到着順にまとめられる。各便を可能な限り早く出せば、候補日は到着日＋発送間隔の整数倍だけ。締切時刻・処理個数の DP で、前便を間隔以前の候補日から選び、積載上限内の前処理数の最小を deque で管理する。

**関連問題：** [ABC374F](https://atcoder.jp/contests/abc374/tasks/abc374_f)
