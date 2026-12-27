---
title: 行交換・列交換で市松模様を作る
documentation_of: ../../daily/algorithm/CheckerboardLineSwaps.hpp
---

二値盤面に対し、任意の二行または任意の二列を丸ごと入れ替えて、上下左右に異なる色が並ぶ市松模様を作る。左上の色は問わない。

## API

`checkerboard_line_swaps(p)`（名前空間 `eez::daily::board`）

`optional<LineSwaps>`。`rows` と `columns` は各軸の交換対で、総数が最小。どちらを先に実行してよい。不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CheckerboardLineSwaps.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto s=checkerboard_line_swaps({"011","011","100"});
    assert(s && s->rows.size()+s->columns.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

各セルは最初の行と列から $P_{ij}=P_{i0}\oplus P_{0j}\oplus P_{00}$ と復元できなければならない。この条件は交換で不変。成立すれば、両軸の二値列を個別に交互にすることで十分。先頭の色ごとに両方向の不一致数を数え、対で交換すれば一手で二つ直る下界を達成する。

## 計算量と契約

時間 $O(HW)$、空間 $O(H+W)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
