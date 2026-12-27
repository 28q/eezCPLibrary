---
title: 同行と同値の重複を禁止して盤上の値の総和を最大化する
documentation_of: ../../daily/algorithm/DistinctRowValueHarvest.hpp
---

整数盤から一行につき高々1セルを選び、選択セルの値が互いに異なるようにする。得られる値の総和の最大を求める。

## API

`distinct_row_value_harvest(matrix)`。最大12行・各行100列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctRowValueHarvest.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=distinct_row_value_harvest({{1,3},{3,4}}); assert(p.score==7 && p.cells.size()==2);
}
~~~
{% endraw %}

## 正当性

値ごとに使用可能な行とその代表セルをまとめる。値を一つずつ処理し、使った行の集合に対して、値を捨てるか、未使用で対応する一行に割当てるかを比較する。処理順により同一値の再利用は起きない。

## 計算量・制約

正の異なる値数を $D$ として時間 $O(HW\log(D+2)+DH2^H)$、復元表を含む空間 $O(D2^H+HW)$。
