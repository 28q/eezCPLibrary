---
title: 列区間への加算・行全体の初期化後の点の値
documentation_of: ../../daily/algorithm/ColumnAddRowResetQueries.hpp
---

全0の整数行列で、連続する列への全行加算、指定行全体を定数にする代入、セル値照会が順に与えられる。全照会への答えを求める。

## API

`column_add_row_reset_queries(h,w,ops)`。`MatrixEdit::add(l,r,value)` は半開列区間、`reset(row,value)` は行代入、`get(row,col)` は照会。加算量・代入値は32ビット。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColumnAddRowResetQueries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    using E=MatrixEdit;
    auto ans=column_add_row_reset_queries(2,3,{E::add(0,2,3),E::reset(1,9),E::add(1,3,-4),E::get(1,1)});
    assert(ans.front()==5);
}
~~~
{% endraw %}

## 正当性

照会を直前の同行代入に紐づけ、代入時点の列加算累計を引く。照会時に同列の現在の累計を足すと、代入後の差分だけが残る。列区間加算は両端の差分をFenwick木で管理する。

## 計算量・制約

操作数 $Q$ として時間 $O(H+W+Q\log(W+1))$、領域 $O(H+W+Q)$。$1\le H,W$、$Q<2^{31}$。
