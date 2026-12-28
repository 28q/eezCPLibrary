---
title: 追加・除去・列間移動に費用がある柱を最小費用で等高化する
documentation_of: ../../daily/algorithm/TerrainLevelRelocationCost.hpp
---

各柱の高さと、一単位の追加・除去・他の柱への移動の三つの費用が与えられる。 すべてを同じ高さにする最小費用と、それを達成する最小の高さを返す。

## API

`terrain_level_relocation_cost(heights,add,erase,move)`。$N\le10^6$、高さ・単価は非負32ビット。事前上界 $N(\max h-\min h)\max(A,R)$ が64ビットを超える場合は例外。高さは最小の初期高から最大の初期高の範囲で選ぶ。

~~~cpp
#include "daily/algorithm/TerrainLevelRelocationCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>x{0,4};auto z=terrain_level_relocation_cost(x,3,3,1);assert(z.first==2&&z.second==2);
}
~~~

## 正当性と計算量

目標高で不足を $D$、余剰を $S$ とする。移動単価は追加と除去の和との小さい方まででよく、$\min(D,S)$ 単位を移す。$D\le S$ の区間では費用は $R(S-D)+M D$、$S\le D$ では $A(D-S)+M S$。前者・後者とも凸で、平均高さでの傾きは $M\le A+R$ により減少しない。差分の符号を二分探索する。

時間 $O(N\log V)$、空間 $O(1)$。高さ範囲幅が定数なら $O(N)$。
