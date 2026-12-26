---
title: 出発点から全家を訪問できる最も狭い標高帯を求める
documentation_of: ../../daily/algorithm/PostmanAltitudeBand.hpp
---

標高盤・出発点・家の集合に対し、縦横斜めに隣り合うセルを歩いて全家を訪問する。経路上の最高標高と最低標高の差を最小化する。

## API

`postman_altitude_band(a,start,houses)`。出発点と家がすべて帯に含まれること。空の家集合も可。辺ごとの高低差制限ではない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PostmanAltitudeBand.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=postman_altitude_band({{1,4,7}},{0,0},{{0,2}});
    assert(b.width==6 && b.low==1 && b.high==7);
}
~~~
{% endraw %}

## 正当性

下限を高くすると使えるセルは減るので、到達に必要な最小上限は下がらない。ソートした実在標高に対して2本のポインタを動かし、各候補帯で出発点から到達できるか確認する。

## 計算量・制約

$S=HW$、異なる標高数 $D$、家の指定数 $P$ として時間 $O(S\log S+DS+P)$、領域 $O(S)$。
