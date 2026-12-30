---
title: セル属性に応じたスタック移動・反転の高さ閾値到達時刻
documentation_of: ../../daily/algorithm/ColoredStackBoard.hpp
---

異なる開始セルの駒を番号順に動かす。駒とその上の山を白ならそのまま、赤なら上下反転して移す。移動先が青または盤外なら、その駒の向きを反転して一度だけ再試行する。

## API

`colored_stack_board(colors,pieces,round_limit)`。色 0,1,2 が白・赤・青。方向は上0・右1・下2・左3。ターンは1始まり、駒番号は0始まり。到達しなければ空。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColoredStackBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(!colored_stack_board({{0,0}},{{{0,0},1}},10));
}
~~~
{% endraw %}

## 正当性

各セルで駒番号を下から上に並べ、能動駒以降の接尾辞だけを切り離す。着地色の規則を適用して連結し、移動した駒の位置も更新する。積み上げ直後に判定するので、同ターン中に再度動く駒を見落とさない。

## 計算量・制約

セル数 $N$、駒数 $P$、制限 $R$ で時間 $O(N+PR)$、領域 $O(N+P)$。継続中は各山が最大3段なので1手は定数時間。
