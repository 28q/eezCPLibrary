---
title: 二駅から等距離となる拠点候補数を木上で照会
documentation_of: ../../daily/algorithm/EquidistantDepotCandidateCounts.hpp
---

## 問題

木と駅対に対する照会が与えられる。各照会について、その二駅からの距離が等しくなる拠点候補の数を求める。

## API

`EquidistantDepotCandidateCounts(parent)` で初期化。`count(a,b)` は距離が等しい全駅数。同じ駅を指定すれば $N$。

## 計算量

構築時間・空間 $O(N\log N)$、各照会 $O(\log N)$。

## なぜ正しいか

二駅間距離が奇数なら中点が辺の途中なので該当駅はない。偶数なら中点の駅を求め、そこから両端方向に伸びる二枝を除いた全ての駅が答え。木を根付けておけば、子側の枝なら部分木サイズ、親側ならその補集合が使える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EquidistantDepotCandidateCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,1};EquidistantDepotCandidateCounts a(p);
    assert(a.count(1,2)==1 && a.count(0,0)==4);
}
~~~
{% endraw %}
