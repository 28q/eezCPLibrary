---
title: 上下左右の最寄り残存セルの平均未満を同時削除する反復の重み和累計
documentation_of: ../../daily/algorithm/SightlineEliminationRounds.hpp
---

正の整数行列に対し、各残存セルを上下左右それぞれの最寄り残存セルの平均と比較する。平均未満のセルを同時削除し、削除するセルがなくなるまで繰り返す。 削除が生じない最終反復も含む各反復開始時の残存重み和とその総和を求める。

## API

`sightline_elimination_rounds(scores)`。空盤のラウンド数は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SightlineEliminationRounds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=sightline_elimination_rounds({{3,1,2}}); assert(v.total==14 && v.sums.size()==3);
}
~~~
{% endraw %}

## 正当性

四方向の隣人を双方向リストで管理する。脱落の判定が変わるのは、直前に脱落したマスの隣人だけである。各ラウンドの脱落者を全員決定してからリストから外すので、同時判定を保存する。

## 計算量・制約

時間・空間ともに $O(HW)$。累計が符号付き64ビットを超えれば例外。
