---
title: 行と列の論理和で作られた二値行列を逆構成する
documentation_of: ../../daily/algorithm/RowColumnOrPreimage.hpp
---

目標の二値行列に対し、各セルを「その行または列に1が存在するか」で一斉に置き換えると目標に一致する二値行列を一つ構成する。

## API

`row_column_or_preimage(g)`。縦横正の0/1盤。返す元盤の1セルは、それぞれを1にしても目標の0と矛盾しない全候補。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowColumnOrPreimage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=row_column_or_preimage({"11","10"});
    assert(a&&(*a==Bits{"10","00"}));
}
~~~
{% endraw %}

## 正当性

目標に0がある行・列の全元セルは0でなければならない。それ以外をすべて1とした最大候補でも作れない目標の1は、候補を減らしても作れない。候補を実際に変換して一致を調べれば十分。

## 計算量・制約

時間 $O(HW)$、出力を除く領域 $O(H+W)$。
