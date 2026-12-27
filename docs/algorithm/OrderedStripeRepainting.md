---
title: 指定した順の水平色帯に塗り直す最少マス数を求める
documentation_of: ../../daily/algorithm/OrderedStripeRepainting.hpp
---

既に着色された盤と色列に対し、上から指定順の非空な水平帯となるように、最少何マスの色を変えるかを求める。

## API

`ordered_stripe_repainting(board, palette)`。色列が空なら行のない盤だけを受理する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedStripeRepainting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=ordered_stripe_repainting({"WW","WB","RR"},"WBR"); assert(z && z->first==1 && z->second.size()==3);
}
~~~
{% endraw %}

## 正当性

最終行を直前の帯に追加するか、そこから新しい帯を始めるかの二択。行の色別個数から一致しないマス数を加え、選択を逆にたどって境界を求める。

## 計算量・制約

色列長 $K$、時間 $O(H(W+K))$、空間 $O(HK+K)$。
