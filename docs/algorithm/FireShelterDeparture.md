---
title: 広がる火を避けて避難所へ着ける最遅の出発を求める
documentation_of: ../../daily/algorithm/FireShelterDeparture.hpp
---

火は毎分四近傍に広がり、壁を通らない。出発を遅らせてから毎分一歩ずつ避難所へ進む。通常のマスでは火より先に去り、避難所だけ同着を許すとき、最も長く待てる時間を求める。

カタログでは一般グラフ向けの[共通操作](EscapeBeforeSpread.hpp.html)に統合した。この盤面専用APIと例は従来どおり利用できる。

## API

`fire_shelter_departure(board,start,shelter)`。.は床、Fは初期火、#は壁。possible=trueでlatestが空なら無制限。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FireShelterDeparture.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=fire_shelter_departure({"...","###","F##"},{0,0},{0,2}); assert(p.possible && !p.latest);
}
~~~
{% endraw %}

## 正当性

多点BFSで火の到着時刻を固定する。ある出発時刻での避難は、火の締切を満たしたセルだけに進むBFSで判定でき、待ち時間について単調。全マス数分待っても到着できれば、経路の全マスは火の到達成分の外である。

## 計算量・制約

$S=HW$ として時間 $O(S\log(S+1))$、空間 $O(S)$。
