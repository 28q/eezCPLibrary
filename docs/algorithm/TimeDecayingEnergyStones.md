---
title: 得点が時間で目減りする石を使う順序と採否を選んで最大合計を求める
documentation_of: ../../daily/algorithm/TimeDecayingEnergyStones.hpp
---

各石には使用にかかる時間、時刻0での得点、単位時間あたりの落ち幅がある。得点は使用開始時に決まり、負にはならない。一度に一つだけ使える。 一部を好きな順に使って得る最大得点を返す。

## API

`time_decaying_energy_stones(stones)`、各 `DecayingStone{duration,reward,loss}` は非負32ビットで durationは正。全所要時間合計100万以下。

~~~cpp
#include "daily/algorithm/TimeDecayingEnergyStones.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<DecayingStone>a{ {2,10,3},{1,8,5} }; assert(time_decaying_energy_stones(a)==15);
}
~~~

## 正当性と計算量

得点0の石を使う必要はない。二石 $i,j$ の未切捨て得点和では順序 $i,j$ の方が有利になる条件は $s_i l_j\le s_j l_i$。逆転を交換した際、得点が0未満になる項は0へ切り上げるだけなので、正の得点を得る最適な選び方の価値は下がらない。比の順に整列後、使用時間を状態として採用・非採用を選ぶ。

合計所要時間 $T$、石数 $N$ に対し時間 $O(N\log N+NT)$、空間 $O(N+T)$。
