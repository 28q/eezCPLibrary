---
title: 傷セルだけを重なり可の正方形で覆う最少枚数と配置を求める
documentation_of: ../../daily/algorithm/OverlappingSquareCarpets.hpp
---

二値床の1セル全てを覆い、0セルを一度も覆わないよう、軸平行な整数正方形のカーペットを置く。サイズ自由・重複被覆可の最小枚数と一例を求める。

## API

`overlapping_square_carpets(board)`。10×10以下。硬い上限内での厳密探索。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OverlappingSquareCarpets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("0111");b.emplace_back("1111");b.emplace_back("1111");assert(overlapping_square_carpets(b).size()==2);
}
~~~
{% endraw %}

## 正当性

包含される正方形はより大きな全1正方形に置換できる。各未被覆セルを含む極大正方形を全て試す。どの一枚にも同時に含まれない未被覆セルの貪欲集合は必要枚数の下界となる。

## 計算量・制約

セル数 $V$、候補数 $C$、探索節点数 $T$ として時間 $O(V^3+C^2+TV C)$、空間 $O(V C+V^2)$（10×10固定長マスク）。探索節点は最悪指数個。
