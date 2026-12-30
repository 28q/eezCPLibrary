---
title: 有効期限付きセル印と方向優先順を用いた複数点の合流時刻
documentation_of: ../../daily/algorithm/PriorityScentWalkers.hpp
---

複数の駒が各位置に期限付きの自分の印を残す。各手で無印の隣マスを最優先、なければ自分の印を選び、向き別の優先順で同時移動する。同着は最小番号だけを残す。1駒になる最初の手を求める。

## API

`priority_scent_walkers(h,w,walkers,life,limit)`。番号は入力順。各 `ScentWalker` に位置、向き、各向きでの優先順を与える。0/1/2/3 は上・右・下・左。合法手がない場合はその場に留まる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PriorityScentWalkers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    ScentWalker x{{0,0},0,{}}; for(auto& row:x.order) row={0,1,2,3}; assert(priority_scent_walkers(1,1,{x},2,6)==0);
}
~~~
{% endraw %}

## 正当性

移動候補は移動前の印だけで決定する。到着先ごとに最小番号を残してから印を上書きすることで、同時移動の順序に依存しない。印には最後に有効な時刻を記録する。

## 計算量・制約

$S=HW$、駒数 $M$、実行手数 $T$ として時間 $O(S+M+T(S+M))$、空間 $O(S+M)$。
