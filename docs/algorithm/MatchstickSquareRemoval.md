---
title: 全ての軸平行正方形を壊す最少のマッチ棒除去を求める
documentation_of: ../../daily/algorithm/MatchstickSquareRemoval.hpp
---

N×Nセルの格子辺の一部が欠けている。残るどの大きさの正方形の周にも少なくとも一本の欠損を作るため、追加で抜く棒を最少化する。

## API

`matchstick_square_removal(n,missing)`。1..5。0始まりの辺番号は行ごとに水平N本・縦N+1本を交互に並べ、最後は水平N本。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MatchstickSquareRemoval.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(matchstick_square_removal(1,{}).size()==1);
}
~~~
{% endraw %}

## 正当性

残る任意の正方形は最適解でもいずれかの周辺を失うので、その四辺上の単位棒全てに分岐する。辺を共有しない未破壊正方形数は追加除去の下界。深さを増やす探索が最小解を返す。

## 計算量・制約

辺数 $E=2N(N+1)$、正方形数 $S=O(N^3)$、最適手数 $D$。探索時間 $O((4N)^D S)$、補助空間 $O(E+S+D)$。
