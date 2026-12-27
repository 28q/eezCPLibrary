---
title: 単純路で最も重い道路に選ばれる全道路別頻度
documentation_of: ../../daily/algorithm/HeaviestRoadPathFrequencies.hpp
---

## 問題

重み付き木で、始終点の異なる全旅程を対象に、各道路が旅程内の最大重みを取る回数を求める。同じ最大重みが複数なら全て数える。

## API

`HeaviestRoadPathFrequencies::solve(n, edges)` は `vector<uint64_t>` を返す。`Road{u,v,weight}` の端点は 0 始まり、重みは符号付き 64 bit。入力は空でない木に限る。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

重み $w$ 未満の辺を縮約した後、重み $w$ の辺をまとめて足すと森になる。ある辺を切り分けた両側に元の駅が $s,T-s$ 個あれば、その辺が最大に並ぶ順序対は $2s(T-s)$ 個。等しい重みを同時に扱うため同率を落とさない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HeaviestRoadPathFrequencies.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=HeaviestRoadPathFrequencies;
    const std::vector<R::Road> r{{0,1,4},{1,2,4}};
    assert((R::solve(3,r)==std::vector<std::uint64_t>{4,4}));
}
~~~
{% endraw %}
