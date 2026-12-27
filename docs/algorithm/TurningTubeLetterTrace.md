---
title: 交差では直進し曲がり印でだけ折れる線路図の文字を読む
documentation_of: ../../daily/algorithm/TurningTubeLetterTrace.hpp
---

空白・線・英大文字・曲がり印+の盤を上辺の入口から下向きに辿る。通常は直進し、+で左右にあるただ一つの線へ曲がる。通過する文字とセル数を求める。

## API

`turning_tube_letter_trace(board)`。空白は空所。歩数は入口と末尾を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TurningTubeLetterTrace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=turning_tube_letter_trace({"| ","A ","+B"}); assert(p && p->letters=="AB" && p->cells==4);
}
~~~
{% endraw %}

## 正当性

各(位置,進行方向)に次の状態は高々一つしかない。曲がり印以外では交差を含めて向きを保ち、同一状態の再訪時は以後も同じ過程が繰り返す。

## 計算量・制約

時間・空間ともに $O(HW)$。
