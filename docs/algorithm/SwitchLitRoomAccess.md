---
title: 部屋のスイッチで点灯して入れる範囲を拡張する
documentation_of: ../../daily/algorithm/SwitchLitRoomAccess.hpp
---

## 問題

初期照明、通路、各部屋にある照明スイッチから、調査員が明るい通路先へ入りスイッチを全て入れた後の点灯集合と進入集合を求める。

## API

`switch_lit_room_access(walk,lights,on,start)` は点灯集合 lit、進入集合 entered、発見順 discoveryを返す。

無向通路なら1人の調査員でよい。有向では到達済み各部屋から追加の調査員を出せる設定。開始室も明るい必要がある。

## 計算量

N は部屋数、M は通路数、S はスイッチ数。 時間 $O(N+M+S)$、領域 $O(N)$。

## なぜ正しいか

部屋が進入可能になる条件は、点灯済みかつ到達済み部屋から通路があること（開始室を除く）。両条件はいずれも単調で、後から満たされた瞬間にだけキューへ入れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SwitchLitRoomAccess.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=switch_lit_room_access({ {1},{} },{ {1},{} },std::vector<int>{1,0},0); assert(a.entered[1]);
}
~~~
{% endraw %}
