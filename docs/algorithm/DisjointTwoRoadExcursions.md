---
title: 道路を重複使用しない二辺旅程の最大本数
documentation_of: ../../daily/algorithm/DisjointTwoRoadExcursions.hpp
---

## 問題

無向道路網に対して、続けて二本の異なる道路を通る旅程をできるだけ多く作る。各道路は全旅程を通して高々一回利用する。

## API

`DisjointTwoRoadExcursions::solve(n, edges)` は `Trip{start, via, end, first, second}` の列を返す。駅と辺は 0 始まり。非連結可。自己辺なし、多重辺を与えた場合は同じ駅に戻る行程も可。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

全域森の外の各辺を片端に預け、子から順に余った辺を親へ渡す。ある頂点に集まった辺を二本ずつ組み、奇数なら最後の一本を親辺と組む。このため未使用は各成分で高々一本。成分の辺数を $m$ とした上界 $\lfloor m/2\rfloor$ を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointTwoRoadExcursions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,3}};
    assert(DisjointTwoRoadExcursions::solve(4,e).size()==1);
}
~~~
{% endraw %}
