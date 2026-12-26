---
title: 疎な黒セル盤で3×3窓中の黒セル数分布を求める
documentation_of: ../../daily/algorithm/SparseThreeWindowHistogram.hpp
---

縦横が大きな盤と相異なる黒セル座標を与える。含む黒セル数が0..9個の各場合について、該当する3×3窓の配置数を求める。

## API

`sparse_three_window_histogram(h,w,black)`。添字は0始まり。3×3が入らなければ全て0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseThreeWindowHistogram.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=sparse_three_window_histogram(4,4,{{0,0}});
    assert(z[0]==3 && z[1]==1);
}
~~~
{% endraw %}

## 正当性

各黒セルを含む窓の左上は高々9通りしかない。その座標だけのカウンタを増やすと正個数のすべての窓が計数できる。全配置数から正個数窓の数を引けば0個の区分も得られる。

## 計算量・制約

$P$ 個の印に対して時間 $O(P\log P)$、領域 $O(P)$。
