---
title: 地点ごとの残移動数の一度限りの置換による格子到達判定
documentation_of: ../../daily/algorithm/RefillMedicineRoute.hpp
---

障害物付き格子と、指定セルで高々一度ずつ残量を指定値に置換できる操作群が与えられる。初期残量は 0、隣接移動の費用は 1。同じセルに複数の操作があってよい。 指定終点への到達可否を返す。

## API

`refill_medicine_route(g,start,goal,drugs)`。各薬は `BoardMedicine{cell,energy}`。床 `.`、壁 `#`。始終点一致なら真。同じ床に複数の薬を置いてもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RefillMedicineRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(refill_medicine_route({"...."},{0,0},{0,3},{{{0,0},1},{{0,1},2}}));
}
~~~
{% endraw %}

## 正当性

各薬を頂点とし、回復後のエネルギーで次の薬に歩ければ有向辺を張る。実際の移動はこの道になる。逆に歩道から閉路を除いた単純路を使えば各薬は一度しか使わない。同一地点では最大量への補充で常に支配できる。

## 計算量・制約

薬の置かれた相異なるセル数を $K$、薬の総数を $M$ として時間 $O((K+1)HW+M)$、領域 $O(HW)$。エネルギーは非負の int。
