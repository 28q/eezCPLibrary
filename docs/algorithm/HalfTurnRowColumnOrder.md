---
title: 行・列を並べ替えて180度回転で一致する文字盤を構成する
documentation_of: ../../daily/algorithm/HalfTurnRowColumnOrder.hpp
---

12×12以下の文字盤の行・列をそれぞれ任意に並べ替える。180度回転して元と同じになる並びがあれば、その行順・列順を求める。

## API

`half_turn_row_column_order(g)`。各返却順列の先頭が出力の上／左に来る。任意のバイト文字を比較できる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/HalfTurnRowColumnOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=half_turn_row_column_order({"abc","cba"});
    assert(x && x->first.size()==2 && x->second.size()==3);
}
~~~
{% endraw %}

## 正当性

上下で反転する行のペア順自体は実現可能性を変えないので、非順序ペア分割だけを列挙する。固定行順で各列を語として読むと、列はその逆語と対にする必要がある。回文語は同じ語同士で組み、奇数個の余りは中央1本まで。この条件は必要十分である。

## 計算量・制約

行ペア分割数を $P$（奇数行では中央行の選び方を含む）として時間 $O(PHW\log(W+1))$、領域 $O(HW)$。
