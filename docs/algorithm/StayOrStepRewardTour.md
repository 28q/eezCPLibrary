---
title: K 歩の移動または待機による格子上の最大重み和
documentation_of: ../../daily/algorithm/StayOrStepRewardTour.hpp
---

整数報酬盤と開始セル、手数 K を与える。毎手、その場に残るか四近傍へ移り、手の終了時にいるセルの報酬を得る。ちょうど K 手後の最大総得点を求める。

## API

`stay_or_step_reward_tour(a,start,k)`。負報酬も可。Kは0〜4,000,000,000。開始時の点数は加えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StayOrStepRewardTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(stay_or_step_reward_tour({{-2,5}},{0,0},1000000000)==5000000000LL);
}
~~~
{% endraw %}

## 正当性

任意の行動列で最大の報酬を持つ訪問セルに注目する。その初訪問後はずっとそこで待機してよい。そこまでの経路のループも消し、浮いた時間を最大報酬セルで待てば損をしない。したがってセル数を N として高々 N−1 回移動後に待つ最適解があり、それ以降は終点の報酬を掛けて一度に加算できる。

## 計算量・制約

$N=HW$ とすると、$K>0$ で時間 $O(N\min(N,K))$、領域 $O(N)$。
