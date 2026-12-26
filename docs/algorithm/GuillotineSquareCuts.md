---
title: 長方形を一辺平行の直線切りだけで正方形にする最少切断列
documentation_of: ../../daily/algorithm/GuillotineSquareCuts.hpp
---

整数辺長の長方形から、毎回一つの切片を端から端まで直線で二つの整数辺長長方形に切る。全切片が正方形となる最少切断数と順番を求める。

## API

`guillotine_square_cuts(h,w)`。返す各要素の top,left,height,width はその時点の切片、horizontal と offset がその内部での切断方向と距離。縦横1..500。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GuillotineSquareCuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=guillotine_square_cuts(3,5);
    assert(p.size()==3);
}
~~~
{% endraw %}

## 正当性

最初の切断の向きと位置を全て試すと、2枚の切片を正方形にする部分問題は独立となる。各寸法の最少値を小さい順に確定し、選んだ分割を親→子の順に再現すれば合法な切断列になる。

## 計算量・制約

時間 $O(HW(H+W))$、領域 $O(HW)$。
