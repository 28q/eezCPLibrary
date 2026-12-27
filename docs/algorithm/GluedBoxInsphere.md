---
title: 同じ面で直方体を二個まで貼り合わせて内接可能な球の直径を最大化する
documentation_of: ../../daily/algorithm/GluedBoxInsphere.hpp
---

正整数三辺の直方体から一個、または合同な面どうしをぴったり貼れる二個を選ぶ。貼ったあとは一個の直方体にする。 内接可能な球の最大直径と、用いる元添字を返す。

## API

`glued_box_insphere(boxes)`。各辺は正32ビット整数。空列は解なし。同径なら一個での実現を優先。

~~~cpp
#include "daily/algorithm/GluedBoxInsphere.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,3>> a{ {4,4,2},{2,4,4} }; auto z=glued_box_insphere(a); assert(z && z->diameter==4 && z->boxes.size()==2);
}
~~~

## 正当性と計算量

一個の場合の球の直径は最短辺。各箱の三方向について接着面を辺長の昇順対で表し、既処理の同じ面を持つ箱のうち高さ最大のものを相手にする。二箱での短辺は面の短い辺と高さ和の最小のため、それ以外の相手を調べる必要はない。

時間 $O(N\log N)$、空間 $O(N)$。
