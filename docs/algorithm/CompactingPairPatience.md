---
title: 同値近接対を消して行優先に詰め直す盤の最少残数を求める
documentation_of: ../../daily/algorithm/CompactingPairPatience.hpp
---

一列のカードを幅Wに折り返す。八近傍の同値対を消し、残りを元順で左上から詰め直す。最少の残存枚数と一手順を返す。

## API

`compacting_pair_patience(cards,width)`。22枚以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CompactingPairPatience.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(compacting_pair_patience({1,2,2,1},2).left==0);
}
~~~
{% endraw %}

## 正当性

残存カードの集合から盤上順序は一意。現在位置の八近傍に限って同値対を列挙し、削除後の最小残枚数を使う。

## 計算量・制約

訪問状態数 $S$ に対し時間 $O(SN^2)$、空間 $O(2^N+N^2)$。
