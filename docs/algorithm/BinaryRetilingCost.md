---
title: 二色盤の隣接交換と一マス反転を併用する最小費用を求める
documentation_of: ../../daily/algorithm/BinaryRetilingCost.hpp
---

二色の出発盤と目標盤が与えられる。一マスの色を反転する費用F、上下左右に隣接する二セルを交換する費用Sのもとで、目標と一致させる最小費用を求める。

## API

`binary_retiling_cost(from,to,flip,swap)`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BinaryRetilingCost.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits a,b; a.emplace_back("100"); b.emplace_back("001");
    assert(binary_retiling_cost(a,b,10,2)==4);
}
~~~
{% endraw %}

## 正当性

余剰1と不足1を対応させると、マンハッタン距離dの移動には dS、両端で反転すれば2Fかかる。任意の操作列の1の流れを分解するとこの割当により下から評価できる。逆に割当の流れから循環を消し、起点余剰・終点不足の経路で途中の1を終点側から空きへ順送りすれば流量一単位を距離ぶんの交換で運べる。対応のないセルは反転で処理する。ハンガリー法で最小割当を選ぶ。

## 計算量・制約

$K=\max(\#\mathrm{余剰},\#\mathrm{不足})$。時間 $O(HW+K^3)$、空間 $O(K)$、不一致の少ない盤面向け。両費用は非負の32bit整数。
