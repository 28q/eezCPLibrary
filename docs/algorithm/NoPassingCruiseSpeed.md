---
title: 前の走者を追い越さない最大一定速度
documentation_of: ../../daily/algorithm/NoPassingCruiseSpeed.hpp
---

## 問題

終点、各先行走者の初期位置と上限速度が与えられる。先行者は追い付けば減速する。最後尾が終点まで一定速度で走って一度も追い越さない場合の最大速度を有理数で求める。

## API

`maximum(goal, leaders)`。始点は 0、終点は正、各 `Leader{position,speed}` は終点より手前で速度正。整数入力は 32 ビット符号なし。走者がいなければ `nullopt`、いれば既約の分子・分母を返す。

## 計算量

時間 $O(N+\log U)$、空間 $O(1)$。$U$ は返す分数の分子・分母の最大値。

## なぜ正しいか

先行者同士の合流は、いずれかの先行者の自由走行軌跡を追う形になる。最後尾が全ての自由走行軌跡より前に出ないことが必要十分。各軌跡は直線なので、その走者が終点に着くより早くゴールしない条件だけを確認すればよい。自由走行の所要時間が最大の走者が上限を決める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoPassingCruiseSpeed.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=NoPassingCruiseSpeed;std::vector<P::Leader> a{{80,100},{70,10}};
    auto r=P::maximum(100,a);assert(r && r->first==100 && r->second==3);
}
~~~
{% endraw %}
