---
title: 円盤を回して隣接等値を消し、消えないとき平均へ近付ける
documentation_of: ../../daily/algorithm/RotatingDiscErasure.hpp
---

同じ数の目盛を持つ同心円盤に正整数を書き込む。指定番号の倍数の円盤を回し、円周または半径方向に等しい数で隣接する全セルを同時に消す。対象なしなら残った各値を全体平均に向けて1変化させる。全指示後の状態を求める。

## API

`rotating_disc_erasure(a,commands)`。行が円盤。各組は (1始まりの円盤番号の倍数, 符号付き回転量)。正は行を右へ。初期値は正32ビット。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotatingDiscErasure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=rotating_disc_erasure({{1,1,3},{4,5,6}},{{1,0}});
    assert((r==Matrix{{0,0,3},{4,5,6}}));
}
~~~
{% endraw %}

## 正当性

指定円盤を循環シフト後、等値接触の両端を消去候補に印してから一斉に消す。候補がなければ、値×個数と総和を比較すれば平均との大小を浮動小数点なしで判定できる。

## 計算量・制約

セル数 $N=HW$、命令数 $Q$ に対し時間 $O(N+QN)$、領域 $O(N)$。
