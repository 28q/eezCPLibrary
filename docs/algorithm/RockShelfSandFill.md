---
title: 段状の岩の間で砂を一粒ずつ落とし、停止までの堆積を求める
documentation_of: ../../daily/algorithm/RockShelfSandFill.hpp
---

水平・垂直の岩の折線と投入口から砂を一粒ずつ落とす。下・左下・右下の順で最初に空いているセルへ進み、どこにも進めなければ堆積する。最深の岩を越えたら終了する方式と、最深の2段下を床にする方式を扱う。

## API

`rock_shelf_sand_fill(polylines,source,floor,cell_limit=5000000)`。セルは (行,列)、行正方向が下。岩なし・全岩が入口より高いときは入口の行を基準とする。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RockShelfSandFill.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=rock_shelf_sand_fill({}, {0,0},true); assert(!p.escaped && p.sand.size()==4);
}
~~~
{% endraw %}

## 正当性

二粒目は直前に堆積したセルの直上まで同じ経路を辿る。未確定の降下経路をスタックに残し、終端を塞いだら一つ戻って次候補を調べれば、毎回入口から再走査せず同じ順序の全堆積を得る。

## 計算量・制約

折線を展開する長さ $L$、堆積数 $S$、最大深さ $D$、占有点数 $M$。時間 $O((L+S+D)\log(M+2))$、空間 $O(M+D)$（明示上限あり）。
