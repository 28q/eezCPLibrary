---
title: 連番の部屋だけに進める迷路の最長訪問列を求める
documentation_of: ../../daily/algorithm/ConsecutiveRoomRun.hpp
---

1..HWの異なる番号の部屋から、隣のちょうど1大きい番号にだけ進める。四近傍の最長訪問列を求め、同長なら最も小さい開始番号を選ぶ。

## API

`consecutive_room_run(board)`。全番号が1..HWの置換であることを検算。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ConsecutiveRoomRun.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(1,std::vector<int>{3,2,1});auto z=consecutive_room_run(a);assert(z.start==1&&z.path.size()==3);
}
~~~
{% endraw %}

## 正当性

各番号の位置を逆引きし、番号kとk+1が隣接する極大区間を列挙する。各移動の次番号は強制なので最長の区間が答え。

## 計算量・制約

時間・空間 $O(HW)$。
