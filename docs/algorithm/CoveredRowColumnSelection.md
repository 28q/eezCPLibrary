---
title: ちょうど K 列で 1 をすべて覆える行数を最大化する
documentation_of: ../../daily/algorithm/CoveredRowColumnSelection.hpp
---

二値行列と列の選択数 K に対し、行内の全ての 1 が選択列に入る行の数の最大値と列集合を求める。1 が一つもない行も覆われる。

## API

`covered_row_column_selection(bits,k)`。列数は22以下、Kは0以上列数以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CoveredRowColumnSelection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=covered_row_column_selection({"100","101","000"},2); assert(p.first==3 && p.second.size()==2);
}
~~~
{% endraw %}

## 正当性

行を 1 の列集合のビットマスクに集約する。部分集合ゼータ変換で、選択マスクの部分集合にある全行の頻度和を一度に求め、要素数 K の中で最大を選ぶ。

## 計算量・制約

時間 $O(HW+W2^W)$、空間 $O(2^W+W)$。
