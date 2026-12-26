---
title: 箱を時計回りに回して石を障害物まで落とす
documentation_of: ../../daily/algorithm/RotateSettlingBox.hpp
---

石・固定された障害物・空きセルからなる箱を90度時計回りに回す。石が同時に下へ落ちて停止した配置を求める。

## API

`rotate_settling_box(box)`。石 `#`、障害物 `*`、空き `.`。縦横正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotateSettlingBox.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((rotate_settling_box({"#.*","#.."})==Bits{"..",".#","#*"}));
}
~~~
{% endraw %}

## 正当性

回転後の下は回転前の右と一致する。各行の障害物で区切った部分ごとに石を右詰めし、各セルの回転後座標に直接出力すれば、障害物で支えられて止まる配置を得る。

## 計算量・制約

時間 $O(HW)$、出力以外の追加領域 $O(1)$。
