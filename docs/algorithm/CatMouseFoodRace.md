---
title: 壁迷路のネコとネズミで期限内の餌到達を強制できるか判定する
documentation_of: ../../daily/algorithm/CatMouseFoodRace.hpp
---

ネズミとネコが交互に、壁を越えずに縦横一直線へそれぞれの上限まで移動する。停止も可。ネコに捕まるかネコが先に餌へ着けば敗北。ネズミ先手で、相手のどの応手に対しても餌に着ける最少の総手数を求める。

## API

`cat_mouse_food_race(board,cat_jump,mouse_jump)`。M/C/F各一つ、#は壁。空きマス高々64。制限 L 以内の勝利は結果が0以上L以下のとき。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CatMouseFoodRace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(cat_mouse_food_race({"MC.F"},1,3)==1);
}
~~~
{% endraw %}

## 正当性

状態は双方の位置と手番。ネズミが餌にいる終局を距離0とし逆順に勝ちを伝播する。ネズミ番の前状態は最早の勝ち子一つで成立し、ネコ番は全ての子が勝ちと決まったとき最遅の子に1を足す。距離順のキューで各状態の確定は一度だけ。未確定からはネコが勝ち領域への到達を避け続けられる。

## 計算量・制約

空きマス $V$、一地点の最大合法手数 $J$ として時間 $O(HW+V^2J)$、空間 $O(HW+V^2+VJ)$。
