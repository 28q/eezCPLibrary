---
title: 二人が所定ルート上で待ち合わせながら通信費を最小にする
documentation_of: ../../daily/algorithm/JointWalkRadioCost.hpp
---

## 問題

二人に各自の順序付き座標列がある。一手で一人または二人が次へ進むとき、その後の距離二乗の総和を最小化する。

## API

`joint_walk_radio_cost(left,right)`。各ルートは初期位置を含む空でない `pair<int32_t,int32_t>` の列。最後の移動も含め、移動後のユークリッド距離の二乗を足す。最適総和が `uint64_t` に収まらなければ `overflow_error`。

## 計算量

長さを $N,M$ として時間 $O(NM)$、空間 $O(\min(N,M))$。

## なぜ正しいか

状態を二つの列の進度とすると、一手前は左だけ、右だけ、両方の三通り。二人とも待機する手は非負費用を追加するだけなので不要。現在の距離の二乗を三候補の最小に足す漸化式を一行ずつ計算する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/JointWalkRadioCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=std::pair<std::int32_t,std::int32_t>;std::vector<P>a{{0,0},{1,0},{2,0}},b{{1,0},{2,0}};
    assert(joint_walk_radio_cost(a,b)==0);
}
~~~
{% endraw %}
