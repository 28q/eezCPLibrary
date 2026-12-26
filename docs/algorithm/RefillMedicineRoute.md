---
title: 一度きりの回復薬で移動エネルギーを補う
documentation_of: ../../daily/algorithm/RefillMedicineRoute.hpp
---

床と壁、任意地点の使い切り薬が与えられる。初期エネルギー0から隣接移動で1消費し、その場の薬で値を指定量に置換して終点に着けるか判定する。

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
