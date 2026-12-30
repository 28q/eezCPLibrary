---
title: 独立ベルヌーイ試行の組を反復して累積成功数に達する期待回数
documentation_of: ../../daily/algorithm/IndependentPackWaitingTimes.hpp
---

独立ベルヌーイ試行の確率列が与えられる。全試行の組を独立に繰り返し、累積成功数が1,…,Tに初めて達するまでの試行組数の期待値を求める。

## API

`eez::daily::independent_pack_waiting_times(percent,target)`

e[t] は t 枚以上集めるまでの期待値。0 枚は 0、当たり得ない正の目標なら正の無限大。 各確率は 0～100 の整数パーセント。パックの中・パック間で独立。明示的な賞金表から行動を選ぶ TargetCreditRoulette とは異なる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+T)\min(N,T)+N+T)$ 時間、$O(N+T)$ 以下の空間。

## 使用例

~~~cpp
#include "daily/algorithm/IndependentPackWaitingTimes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=independent_pack_waiting_times({50,100},2); assert(q[2]==1.5L);
}
~~~

## 成立する理由

パックの成功枚数分布を、上限 $T$ にまとめながら畳み込む。目標残数 $t$ の漸化式で成功 0 の項だけが自己参照なので、正の成功確率で割って取り除く。

**関連問題：** [ABC382E](https://atcoder.jp/contests/abc382/tasks/abc382_e)
