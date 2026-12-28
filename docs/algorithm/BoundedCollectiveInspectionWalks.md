---
title: 複数の短い点検歩行で全駅を少なくとも一度訪れる
documentation_of: ../../daily/algorithm/BoundedCollectiveInspectionWalks.hpp
---

## 問題

連結無向路線網と点検員数 $K$ が与えられる。全駅を訪問する $K$ 本の歩行を構成し、各本の記録駅数を $\lceil2N/K\rceil$ 以下にする。

## API

`build(n, roads, k)`。$1\le K\le N$。各駅列は空でなく、開始点と終点は自由で、各駅の重複訪問も可。網が非連結なら入力エラー。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

全域木を DFS 往復した駅列は $2N-1$ 個で、隣接項は実際の一本の道路で結ばれる。この列を上限 $\lceil2N/K\rceil$ 個ずつの連続片に切ると $K$ 片以下で全駅を覆える。余った担当には任意の駅一つを割り当てればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BoundedCollectiveInspectionWalks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=BoundedCollectiveInspectionWalks;std::vector<P::Road>e{{0,1},{1,2}};
    auto a=P::build(3,e,2);assert(a.size()==2 && a[0].size()<=3 && a[1].size()<=3);
}
~~~
{% endraw %}
