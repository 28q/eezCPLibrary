---
title: 列反転で全セルが同じ値になる行の本数を最大化する
documentation_of: ../../daily/algorithm/UniformRowsAfterColumnFlips.hpp
---

二値行列の任意の列を一斉反転できる。結果の各行が全0または全1であるような行の本数を最大化する。異なる成功行の値は一致しなくてよい。

## API

`uniform_rows_after_column_flips(bits)`。幅0では全行が条件を満たす。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UniformRowsAfterColumnFlips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=uniform_rows_after_column_flips({"010","101","111"}); assert(v.rows.size()==2 && v.flip=="010");
}
~~~
{% endraw %}

## 正当性

同じ列反転で2行をそれぞれ定数にできるのは、元の2行が一致または互いに補集合である場合に限る。先頭を0に揃えて正規化した文字列で分類し、最大クラスの文字列をそのまま反転マスクにする。

## 計算量・制約

比較木による時間 $O(HW\log H)$、空間 $O(HW)$。
