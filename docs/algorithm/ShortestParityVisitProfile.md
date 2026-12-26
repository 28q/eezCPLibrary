---
title: 全ての訪問偶奇パターンへの最短駅列
documentation_of: ../../daily/algorithm/ShortestParityVisitProfile.hpp
---

## 問題

無向道路網の歩道について、各駅の訪問回数の偶奇を指定する。全偶奇パターンごとに、条件を満たす最短の駅列長を求める。

## API

`shortest_parity_visit_profile(n, roads)`。無向道路、$0\le N\le18$。マスクの第 $i$ ビットは駅 $i$ の訪問回数の奇偶。駅列長は辺数ではなく訪れた駅数。

## 計算量

時間 $O((N+M)2^N)$、空間 $O(N2^N+M)$。

## なぜ正しいか

最後の駅と現在の訪問マスクだけで次の操作が決まる。開始駅を全て長さ 1 で同時に BFS し、一歩進むたび到着駅のビットだけを反転する。各マスクの最初の到達長が最小。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ShortestParityVisitProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((shortest_parity_visit_profile(2,{{0,1}})==std::vector<int>{0,1,1,2}));
}
~~~
{% endraw %}
