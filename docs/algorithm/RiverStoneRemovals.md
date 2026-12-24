---
title: 飛び石を撤去して最短の一跳びを最大にする
documentation_of: ../../daily/algorithm/RiverStoneRemovals.hpp
---

## 問題

両岸と相異なる中間石の座標に対し、高々K個撤去して、残る連続2地点間の距離の最小値を最大化する。

## API

`river_stone_removals(length,stones,budget)` は最大の最小間隔と撤去した元の石番号列を返す。

河口を0、対岸を length とし、両岸は撤去不可。

## 計算量

N は石数、L は河幅。 時間 $O(N\log N+N\log L)$、領域 $O(N)$。

## なぜ正しいか

必要間隔を固定すると、次に残す石は条件を満たす最も左のものが最適。終端だけ近すぎるときは最後に残した中間石を撤去する。必要撤去数の単調性で二分探索できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RiverStoneRemovals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=river_stone_removals(25,std::vector<int>{2,11,14,17,21},2); assert(s.min_gap==4);
}
~~~
{% endraw %}
