---
title: 視線上の隣人との比較で同時脱落する競技の総得点
documentation_of: ../../daily/algorithm/SightlineEliminationRounds.hpp
---

正の得点の盤面に対し、上下左右の最寄り生存者の平均より低い参加者を各回同時に脱落させる。誰も脱落しない最終回を含む、生存者の得点和の累計を求める。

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
