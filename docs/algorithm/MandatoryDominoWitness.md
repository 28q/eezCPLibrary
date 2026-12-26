---
title: 指定セルを必ずドミノで覆う混合敷き詰めを構成する
documentation_of: ../../daily/algorithm/MandatoryDominoWitness.hpp
---

1マス駒でしか覆えないセル、ドミノで必ず覆うセル、自由セルが与えられる。各マスをちょうど1回覆うドミノ・1マス駒の配置を求める。

## API

`mandatory_domino_witness(board)`。文字1・2・?を使用。不能なら nullopt。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MandatoryDominoWitness.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=mandatory_domino_witness({"2?1"}); assert(a && a->size()==1);
}
~~~
{% endraw %}

## 正当性

市松色で二部化し、ドミノを隣接点間の単位流とする。2のセルには容量下限1、?には下限0、1のセルは不使用とし、終端から始端へ戻す辺を加える。整数循環流が敷き詰めと一致する。

## 計算量・制約

$S=HW$ として時間 $O(S^3)$、空間 $O(S)$（使用する下限制約付きフローの一般保証）。
