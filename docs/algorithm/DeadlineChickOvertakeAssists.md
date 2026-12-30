---
title: 一定速度の点列で期限内に K 点を到達させる最少隣接追越数
documentation_of: ../../daily/algorithm/DeadlineChickOvertakeAssists.hpp
---

## 問題

一直線に並んだ一定速度の動物が、放っておくと前の遅い動物を追い越せない。期限内にゴールへ K 匹到着させるのに必要な最少の隣接追い越し補助回数を求める。

## API

`deadline_chick_overtake_assists(x,speed,barn,time,k)`。位置は非負・狭義昇順・ゴール以下、速度と時刻は非負。すべて `uint64_t`。後ろの個体が前の個体を追い越すには隣接する 2 匹を 1 回補助する。

## 計算量

時間 $O(N)$、結果の個体番号を除く追加空間 $O(1)$。

## なぜ正しいか

妨害なしでも間に合わない個体は、自分の後ろから到着する全個体の障害になる。必要な補助回数は到着させる個体それぞれの前方の障害数の和。前にいる候補ほど障害数は少ないので、前から到着可能な $K$ 匹を選ぶのが最適で、この回数で順に追い越せる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DeadlineChickOvertakeAssists.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=deadline_chick_overtake_assists({0,2,5},{4,0,2},8,2,2);
    assert(r && r->assists==1);
}
~~~
{% endraw %}
