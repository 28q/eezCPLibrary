---
title: 第1象限から出られないナイトを原点へ運ぶ最少手数
documentation_of: ../../daily/algorithm/QuadrantKnightDistance.hpp
---

非負座標だけからなる無限盤で、ナイトの位置 (r,c) を原点まで移す最少手数を求める。負座標へ出る経路は使えない。

## API

`quadrant_knight_distance(r,c)`。0始まりで各座標は0..10^18。第1象限のため (1,1) は両側無限の盤と異なり4手。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/QuadrantKnightDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(quadrant_knight_distance(1,1)==4);
    assert(quadrant_knight_distance(1,2)==1);
}
~~~
{% endraw %}

## 正当性

大・小の座標を x,y とする。1手で最大座標は高々2、座標和は高々3しか変わらず、手数は x+y と同じ偶奇。従って両下界以上の最小の同偶奇値が下界。x≤6 は有限BFSで直接確認すると例外は (1,0),(1,1),(2,2)。x≥7 で y>0 なら (x−2,y−1)、y=0 なら (x−2,1) へ戻すと次点は例外でなく、下界の各条件は元の手数−1で満たされる（x=y でも和の下界が最大座標条件を満たす）。帰納法で上界も一致する。

## 計算量・制約

時間・領域 $O(1)$。
