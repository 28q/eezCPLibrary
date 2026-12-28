---
title: 各候補行から一項を選んで全体のビットORを最小化する
documentation_of: ../../daily/algorithm/MinimumRowChoiceOr.hpp
---

非負32bit整数の候補を行ごとに与える。各行からちょうど一つずつ選び、全選択値のビットORの数値を最小にする。

## API

`minimum_row_choice_or(rows)`。空の行集合のORは0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumRowChoiceOr.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::vector<std::uint32_t>> a{{1,2},{2,4}}; auto z=minimum_row_choice_or(a);assert(z && z->mask==2);
}
~~~
{% endraw %}

## 正当性

許可ビット集合Mで各行にMの部分集合である値が一つ以上あれば、そのビットだけで全行を選べる。上位ビットから消して可否を調べれば数値の辞書順最小が得られる。

## 計算量・制約

候補総数 $V$、固定32bitとして時間 $O(32V)$、追加空間 $O(H)$。
