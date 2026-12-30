---
title: 1 空きセルの 5×5 格子における二値ナイト移動の制限深さ到達性
documentation_of: ../../daily/algorithm/TwoColorKnightHole.hpp
---

5×5盤に二色のナイトを12個ずつと空き一マスを置く。空きへ通常のナイト跳躍を繰り返して指定の目標盤に移す最小手数を、上限十手以内で求める。

## API

`two_color_knight_hole(from,to,limit=10)`。各行は0,1,空白の5文字。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoColorKnightHole.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits a; for(auto r:{"11111","01111","00 11","00001","00000"}) a.emplace_back(r);
    Bits b=a; std::swap(b[2][2],b[0][1]); assert(two_color_knight_hole(a,b)==1);
}
~~~
{% endraw %}

## 正当性

跳躍は可逆である。出発盤から床(L/2)、目標盤から天井(L/2)の半径でBFSし、共通状態に至る距離和を最小化する。長さL以下のどの解もこの分割に含まれる。

## 計算量・制約

上限 $0\le L\le10$、両方向で実際に発見した状態数 $S$ に対し期待時間・空間 $O(S)$。
