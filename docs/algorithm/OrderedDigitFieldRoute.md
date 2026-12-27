---
title: 同じ番号が複数ある格子で指定順に印を踏む最短距離を求める
documentation_of: ../../daily/algorithm/OrderedDigitFieldRoute.hpp
---

障害物のない文字格子で印列の最初の印から開始し、次の各印を順に少なくとも一度踏む。どの同名セルを使うか選び、上下左右に進む最小歩数を求める。

## API

`ordered_digit_field_route(board,marks)`。同じ印を続けると同セルで達成できる。空の要求は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedDigitFieldRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("SA21"); b.emplace_back("G111");
    assert(ordered_digit_field_route(b,"S12G")==7);
}
~~~
{% endraw %}

## 正当性

前段の到達費用にマンハッタン距離を足した最小値は、全行の左右、次に全列の上下の走査で正確に伝播する。その後で次の印以外を無限に戻す。

## 計算量・制約

印列長 $L$、セル数 $V$ として時間 $O(LV)$、空間 $O(V)$。
