---
title: 互いに素な二つの完全な担当部分木の最大重み和
documentation_of: ../../daily/algorithm/DisjointWholeDepotSubtrees.hpp
---

## 問題

重み付き根付き木から二つの駅を選ぶ。それぞれの全子孫を含む担当区間が重ならないとき、担当駅重みの合計の最大値と二駅の例を求める。

## API

`maximum(parent, weight)` は `optional<Plan>`。重みは符号付き 32 ビット。二根を必ず選ぶので負の答えもあり、適切な二根がなければ `nullopt`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

二つの根が祖先・子孫でなければ、その最小共通祖先から見て異なる子枝にいる。部分木和と各子枝内で最大の完全部分木を後順で計算しておき、異なる二枝の最大候補を組み合わせる。各対は最小共通祖先で考慮される。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointWholeDepotSubtrees.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0};std::vector<std::int32_t>w{15,-4,-1};
    auto r=DisjointWholeDepotSubtrees::maximum(p,w);assert(r && r->sum==-5);
}
~~~
{% endraw %}
