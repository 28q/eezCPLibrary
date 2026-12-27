---
title: 読書順に走るトロッコが最初に衝突するマスと時刻を求める
documentation_of: ../../daily/algorithm/ReadingOrderRailCollision.hpp
---

レール図のトロッコが上から下・左から右の順で各tickに一歩進む。曲線で向きを変え、交差点では各車が左・直進・右を繰り返す。指定tickまでの最初の同一マス衝突を求める。

## API

`reading_order_rail_collision(tracks,tick_limit)`。レールは | - / バックスラッシュ +、車は ^ > v <。各車の真下には対応する直線があるものとする。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ReadingOrderRailCollision.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=reading_order_rail_collision({">-<"},1); assert((v && v->at==Cell{0,1} && v->tick==1));
}
~~~
{% endraw %}

## 正当性

各tick開始時の位置で処理順を固定する。移動前に元位置を占有表から外し、移動先に既動車・未動車のどちらがいてもその瞬間に衝突とする。車ごとの交差点カウンタを保持するので、曲がる順序は個別に再現される。

## 計算量・制約

車数 $P$、時刻上限 $T$ として時間 $O(HW+TP\log(P+2))$、空間 $O(HW+P)$。
