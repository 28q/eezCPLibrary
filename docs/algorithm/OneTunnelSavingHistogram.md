---
title: 壁抜け移動を一回許すと短縮される始終セル対を時間差別に数える
documentation_of: ../../daily/algorithm/OneTunnelSavingHistogram.hpp
---

壁迷路で一度だけ連続K歩以内を壁の有無に関係なく動き、その前後は床上の四近傍だけを進む。各壁抜けの開始・終了床セルの順序対ごとに最短時間を求め、元の道より正に短縮される対を分類する。

## API

`one_tunnel_saving_histogram(board,s,t,k)`。盤は . と #。同じ両端間の抜け方の違いは別に数えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OneTunnelSavingHistogram.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=one_tunnel_saving_histogram({".#.","..."},{0,0},{0,2},2); assert(v && v->ordinary==4 && v->counts.at(2)==1);
}
~~~
{% endraw %}

## 正当性

通常の始点距離と終点距離を別々にBFSする。壁抜けの両端を固定するとその区間の最短はマンハッタン距離であり、二つの通常距離を前後に足すだけで、その対での最短が決まる。

## 計算量・制約

時間 $O(HW\min(H,2K+1)\min(W,2K+1)\log(HW+2))$、空間 $O(HW)$。
