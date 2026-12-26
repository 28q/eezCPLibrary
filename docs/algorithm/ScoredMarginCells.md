---
title: 指定した行・列の個数だけセルを選び得点を最大化する
documentation_of: ../../daily/algorithm/ScoredMarginCells.hpp
---

整数得点盤と行・列の選択個数を与える。使用可能なセルを各1回まで選んで両方の個数を厳密に満たす配置のうち、総得点最大のものを求める。

## API

`scored_margin_cells(a,allowed,rows,cols)`。allowedは選べるセルが1、行列ごとの個数は非負。得点は負も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ScoredMarginCells.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=scored_margin_cells({{3,8},{7,2}},{"11","11"},{1,1},{1,1});
    assert(a&&a->score==15);
}
~~~
{% endraw %}

## 正当性

各行から各列への選択可セルに容量1の辺を置き、始点→行と列→終点の容量を指定個数にする。行列の合計個数が等しいとき、その総量を満たす整数流は条件を満たす配置と一対一。セルの費用を全セルの最大点からの差にすれば、最小費用が最大得点に対応する。

## 計算量・制約

$N=HW$、選択数 $F$ として時間 $O(N+FN\log(H+W))$、領域 $O(N)$。空でない長方形のみ。
