---
title: 一点以上を選んだ区間の符号付き報酬を最大にする
documentation_of: ../../daily/algorithm/SignedIntervalHitRewards.hpp
---

列上の位置を任意個選ぶ。指定された各区間に選ばれた位置が一つでもあれば、その区間の報酬を一度得る。負の報酬を含めた総得点を最大化する。

## API

`eez::daily::signed_interval_hit_rewards(n,intervals)`

最大報酬と達成する選択位置列を返す。何も選ばなくてもよい。 区間は空でない 0 始まり半開 {l,r,score}。同じ区間を複数登録した場合、それぞれ一度ずつ数える。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O((N+M)\log N)$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SignedIntervalHitRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=signed_interval_hit_rewards(3,{ {0,2,5},{1,3,7},{1,2,-20} }); assert(q.score==12);
}
~~~

## 成立する理由

最後に選んだ位置を状態とし、右端を左から走査する。新位置を選ぶ状態は直前全体の最大から始める。その右端で終わる区間報酬は、最後の選択点が区間内の状態すべてに一括加算する。

**関連問題：** [AtCoder DP W](https://atcoder.jp/contests/dp/tasks/dp_w)
