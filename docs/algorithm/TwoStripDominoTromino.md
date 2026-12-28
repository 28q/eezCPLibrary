---
title: 欠けのある二行帯をドミノとLトロミノで敷き詰める数を求める
documentation_of: ../../daily/algorithm/TwoStripDominoTromino.hpp
---

二行の帯の各列について使用不能セルを指定する。全ての使用可能セルを、回転を許す二連ドミノとL字三連トロミノで敷き詰める方法を数える。

## API

`two_strip_domino_tromino(blocked,mod)`。blockedのbit0は上・bit1は下。空帯は1通り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoStripDominoTromino.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(two_strip_domino_tromino({0,0,0},100)==5 && two_strip_domino_tromino({3,3},100)==1);
}
~~~
{% endraw %}

## 正当性

左列の最初の空きセルを取るピースを列挙する。任意の敷き詰めにはそのセルを取るピースが一枚だけあるので重複しない。次列に張り出した二ビットだけを境界状態として渡す。

## 計算量・制約

時間 $O(W)$、追加空間 $O(1)$。
