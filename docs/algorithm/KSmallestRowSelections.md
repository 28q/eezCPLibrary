---
title: 整列した各行から一つずつ取る総和の小さいK個を重複込みで求める
documentation_of: ../../daily/algorithm/KSmallestRowSelections.hpp
---

各行が非減少の整数列を与える。各行から一要素ずつ選んだ総和を選択位置が異なるものは別として数え、小さい順にK個まで返す。負数・異なる行長を許す。

## API

`k_smallest_row_selections(rows,k)`。0行の唯一の総和は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KSmallestRowSelections.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a; a.emplace_back(std::initializer_list<int>{1,2});a.emplace_back(std::initializer_list<int>{0,1}); auto z=k_smallest_row_selections(a,3); assert((z==std::vector<std::int64_t>{1,2,2}));
}
~~~
{% endraw %}

## 正当性

途中でK番目より後ろにある部分和は、次の行の最小値を足してもそれ以下の候補が既にK個ある。各部分和と次の行からなる昇順列をヒープで併合し、先頭K個だけ保持する。

## 計算量・制約

入力長 $V$、行数 $H$。時間 $O(V+HK\log(K+1))$、追加空間 $O(K)$。部分和は64bit以内を要する。
