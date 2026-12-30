---
title: 行と列の和集合上の指定点数が K となる行列添字対数
documentation_of: ../../daily/algorithm/CandyCrossTotals.hpp
---

疎な飴の座標を与える。行と列を1本ずつ選び、両者の和集合に含まれる飴がちょうど K 個となる交点の数を求める。

## API

`candy_cross_totals(h,w,marks,k)`。同じマスの重複登録は拒否。K≥0、縦横正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CandyCrossTotals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(candy_cross_totals(2,2,{{0,0}},1)==3);
}
~~~
{% endraw %}

## 正当性

行・列ごとの飴数のヒストグラムを掛け合わせ、両者の単純和が K になる組を一度数える。飴のある交点だけ真値は1小さいので、単純和 K なら1を引き、K+1なら1を足す。

## 計算量・制約

飴 $P$ 個で時間 $O(H+W+P\log P)$、領域 $O(H+W+P)$。ソートは重複座標検査のため。
