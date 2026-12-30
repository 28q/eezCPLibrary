---
title: 三成分の異なる二成分を 1 減らし第三成分を 2 増やす単一成分化
documentation_of: ../../daily/algorithm/ThirdColorBallConversions.hpp
---

三色の球の個数が与えられる。一手で異なる二色から一球ずつ取り、残り一色の球二個に変える。 各色を最終色にする最短手数を返し、不可能な色は解なしとする。

## API

`third_color_ball_conversions(counts)`。各色の個数は非負32ビットで、空の入力状態はどの目標色にも0手。

~~~cpp
#include "daily/algorithm/ThirdColorBallConversions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=third_color_ball_conversions({1,2,2}); assert(z[0]==2 && !z[1] && !z[2]);
}
~~~

## 正当性と計算量

目標色以外の二色の個数を $x\le y$ とすると各操作で差は3の倍数だけ変わる。従って $x\equiv y\pmod3$ が必要で、$y$ は一手で高々1しか減らない。まず両色を $x$ 回消し、残る三個ずつを、目標色と一個を混ぜ、できた二球を残り二個と順に混ぜて目標色へ変える。これでちょうど $y$ 回。目標色も少ない方の色も0で他一色だけが残る開始状態は一手も動けない。

時間・空間 $O(1)$。
