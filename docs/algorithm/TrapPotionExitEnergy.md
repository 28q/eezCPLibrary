---
title: 初回だけ頂点重みを加算する非負残量制約付き経路の最大終端値
documentation_of: ../../daily/algorithm/TrapPotionExitEnergy.hpp
---

正のセルの薬は一度だけ回収でき、負のセルの罠を初めて踏むときは残量から費用を支払う。壁つき四近傍盤、初期残量、入口・出口に対し、出口で得られるエネルギーの最大値を求める。

## API

`trap_potion_exit_energy(board,initial,start,goal)`。−100000は壁、それより大きな負数は罠。出入口は0。罠は15個以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TrapPotionExitEnergy.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=trap_potion_exit_energy({{0,-2,0},{4,-100000,1}},0,{0,0},{0,2}); assert(p && *p==3);
}
~~~
{% endraw %}

## 正当性

罠以外の連結成分内は無料で自由に往復できるので、到達した全成分の薬を回収してよい。踏んだ罠の集合を固定すると、到達領域は入口の成分とそれらに隣接する成分で決まり、残量も一意。現在到達できる未踏の罠を支払える場合だけ集合に加える。

## 計算量・制約

罠数 $T$ とし時間 $O(HW+2^T T^2)$、空間 $O(HW+2^T+T^2)$。罠に接する成分は高々 $4T$。
