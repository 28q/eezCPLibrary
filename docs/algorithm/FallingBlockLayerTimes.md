---
title: 縦に落ちるブロックが全列そろって消える時刻を求める
documentation_of: ../../daily/algorithm/FallingBlockLayerTimes.hpp
---

各列の異なる正の高さに単位ブロックを置く。各整数時刻に全列の最下段が埋まっていればそれを消し、残りを下から順に可能なら1段落とす。各ブロックが盤から消える時刻を求める。

## API

`falling_block_layer_times(w,blocks)`。要素は (0始まり列,1始まり高さ)。消滅時刻 t のブロックは t+0.5 には既にない。初期に同じセルを占めてはならない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FallingBlockLayerTimes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=falling_block_layer_times(2,{{0,1},{1,3},{1,6}});
    assert(x[0]==3 && x[1]==3 && !x[2]);
}
~~~
{% endraw %}

## 正当性

列内の上下関係は不変で、下から j 番目のブロック同士だけが同時に消える。最も高い初期高さが y ならそのブロックは y 時刻より早く消えない。同一列の高さは狭義増加のため前層の待ちを含めても y までに全列がそろう。いずれかの列に対応層がなければ以降は揃わない。

## 計算量・制約

$P$ 個、$W$ 列で時間 $O(P\log P+W)$、領域 $O(P+W)$。
