---
title: 隣接頂点の整数ラベル差が1となる最大層数
documentation_of: ../../daily/algorithm/MaximumAdjacentTierGrouping.hpp
---

## 問題

無向道路網の駅を連続する空でない層に分け、道路の両端の層差を必ず 1 とする。可能な最大層数と割当を求める。

## API

`maximum_adjacent_tier_grouping(n, edges)`。駅は 0 始まり。層番号も 0 始まりで欠番なし。

## 計算量

時間 $O(\sum_C |C|(|C|+|E_C|))$、空間 $O(N+M)$。

## なぜ正しいか

辺ごとに層が 1 違うから奇閉路は不可。各連結成分では層幅は直径以下である。二部グラフならどの始点からの BFS 層も全辺の差がちょうど 1 になり、直径の端を選べば直径+1 層を達成する。成分間は層範囲を横に並べる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumAdjacentTierGrouping.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=maximum_adjacent_tier_grouping(4,{{0,1},{1,2}});
    assert(p && p->groups==4);
}
~~~
{% endraw %}
