---
title: 候補地点を指定数だけ起動して全ての対象セルに届く最少時間
documentation_of: ../../daily/algorithm/ChooseBroadcastSites.hpp
---

壁・対象セル・起動候補の盤で、候補からちょうど M 個を選ぶ。4近傍に1刻で伝播する信号が全ての対象セルに届く最少時間を求める。未選択の候補も通過できるが、そこに届く必要はない。

## API

`choose_broadcast_sites(a,m)`。0=対象、1=壁、2=候補、候補数は10以下。対象がなければ0時間。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ChooseBroadcastSites.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=choose_broadcast_sites({{2,2,0}},1);
    assert(a&&a->time==1);
}
~~~
{% endraw %}

## 正当性

各候補からBFSを行い、壁を避けて各対象に到達する時間を保存する。選択集合を固定すればある対象に最初に届く時刻はその集合からの距離の最小値であり、最後の対象の時刻はそれらの最大。全候補部分集合でこの値を比較する。

## 計算量・制約

$S=HW$、候補 $C\le10$、対象 $T$ として時間 $O(S+CS+2^C+\binom CM MT)$、領域 $O(S+CT)$。
