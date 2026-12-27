---
title: 障害物に触れない直線を塗る分割ゲームの勝ち初手数
documentation_of: ../../daily/algorithm/BlockedLineSplitGame.hpp
---

空マスと障害物の長方形に対し、空マスと縦横いずれかを選び、両方向に境界か既に塗ったマスまで塗る。途中で障害物に触れる手は敗着。安全な手を打てなくなった側が負けるとき、先手が勝てる初手の数を求める。

## API

`blocked_line_split_game(board)`。空きは .、障害は #。同じ結果でも置いたセルまたは方向が異なる初手は区別する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BlockedLineSplitGame.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=blocked_line_split_game({"."}); assert(v.grundy==1 && v.winning==2);
}
~~~
{% endraw %}

## 正当性

安全な手を打つと現在の自由な長方形の1行または1列がすべて塗られ、両側は干渉しない。その後の値は二つの部分矩形の Grundy 数の XOR。全ての安全な行列から得る値の mex を取る。初手で XOR が0になる行・列にはその長さだけ開始セルがある。

## 計算量・制約

時間 $O(H^2W^2(H+W))$、空間 $O(H^2W^2)$。各辺15以下。
