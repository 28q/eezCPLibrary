---
title: 通過点の方向を反転する格子移動の第 N 回の出口と経路
documentation_of: ../../daily/algorithm/NthTogglingGridWalk.hpp
---

右または下を向く矢印の盤を与える。左上から矢印に従い、離れたセルは毎回反転する。N回目に初めて盤外へ出る座標を求める。

## API

`nth_toggling_grid_walk(bits,n)`。0は下、1は右、n≥1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NthTogglingGridWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("10");assert(nth_toggling_grid_walk(b,2).exit==(Cell{1,0}));
}
~~~
{% endraw %}

## 正当性

先行N−1人の流量を左上から配る。各マスで半数ずつが右下に流れ、奇数なら初期向きに一人多い。最後の人の方向はこの人数の偶奇で決まる。

## 計算量・制約

時間・空間 $O(HW)$。回数は符号なし64bit。
