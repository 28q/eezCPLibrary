---
title: 左右がつながる地図で現在地以外の同地形大陸を列挙する
documentation_of: ../../daily/algorithm/CylindricalOtherContinents.hpp
---

左右端がつながり上下端はつながらない文字地図で、現在位置と同じ文字の四連結領域を調べる。現在の大陸と、それ以外の大陸の面積・代表点を求める。

## API

`cylindrical_other_continents(board,source)`。水平だけwrap。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CylindricalOtherContinents.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("axaxa");assert(cylindrical_other_continents(b,{0,0}).other[0].first==1);
}
~~~
{% endraw %}

## 正当性

現在地から開始して同文字の領域を一度だけ探索する。その後未訪問の同文字を順に探索し、水平辺のみ剰余で反対端に接続する。

## 計算量・制約

セル数 $V$、他成分数 $C$ に対し時間 $O(V+C\log C)$、空間 $O(V)$。
