---
title: 列を変えずにクイーンの衝突を解消する
documentation_of: ../../daily/algorithm/ColumnQueensReposition.hpp
---

各列にクイーン一個の初期位置、配置可能セル、列ごとの変更費用に対し、同じ列内で移動して行・斜線に衝突のない配置にする最小費用を求める。

## API

`column_queens_reposition(initial,allowed,costs={})`（名前空間 `eez::daily::board`）

$N\le13$ の正方形専用。`1` は配置可能。`QueenReposition{cost,row}` の `row[c]` が列 `c` の所在。元の位置から変更するごとに列費用（省略時は一）を一度払う。不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColumnQueensReposition.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=column_queens_reposition({1,3,0,2},{"1111","1111","1111","1111"});
    assert(p && p->cost==0);
}
~~~
{% endraw %}

## 判定の根拠

列順に駒の行を決め、使用済み行・二方向の斜線をビットマスクに記録する。衝突しない候補をすべて調べ、非負費用の途中値が既知の最適候補以上ならその枝を捨ててよい。

## 計算量と契約

最悪時間 $O(N\cdot N!)$、出力を除く空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
