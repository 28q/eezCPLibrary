---
title: 歩いて張った格子辺の柵が囲う部屋の数を求める
documentation_of: ../../daily/algorithm/TracedFenceGates.hpp
---

格子点から上下左右に1辺ずつ進み、通ったすべての辺に柵を張る。同じ辺を歩き直しても柵を増やさない。最後に外部と分かれた有界領域の数を求める。

## API

`traced_fence_gates(path)`。N,S,E,W で歩行を与える。交差は格子点のみ。領域の広さを展開しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TracedFenceGates.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(traced_fence_gates("NESWNESW")==1);
}
~~~
{% endraw %}

## 正当性

柵グラフは歩行から生成されるので常に連結。新しい格子点へ進むと辺・頂点がともに1増え領域数不変。未使用の辺で既存格子点へ進んだ時だけ閉路が1個増え、有界領域が1個生じる（平面グラフの Euler の公式）。

## 計算量・制約

$L$ 歩で時間 $O(L\log L)$、領域 $O(L)$。
