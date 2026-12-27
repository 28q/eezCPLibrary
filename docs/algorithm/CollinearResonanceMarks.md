---
title: 同じ記号の二点を一間隔だけ外挿した共鳴位置を求める
documentation_of: ../../daily/algorithm/CollinearResonanceMarks.hpp
---

同じ記号を持つセルの組P,Qごとに、PとQを結ぶ間隔をそのまま外側へ延長して2P−Q、2Q−Pを印とする。盤内で少なくとも一つの組の印となるセル集合を求める。

## API

`collinear_resonance_marks(board,empty='.')`。記号はバイト文字。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CollinearResonanceMarks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=collinear_resonance_marks({"AA.."}); assert(v.count==1 && v.cells[0]=="0010");
}
~~~
{% endraw %}

## 正当性

共鳴点は定義により同種の二点を順に選んだ2P−Qに限られる。同じ記号ごとの列挙で全候補を作り、座標を盤で一度だけ数える。

## 計算量・制約

記号別個数を $N_c$ として時間 $O(HW+\sum_c N_c^2)$、空間 $O(HW)$。
