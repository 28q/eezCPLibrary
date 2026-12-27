---
title: ちょうど二駅間隔の対が指定数になる道路網の構成
documentation_of: ../../daily/algorithm/PrescribedTwoHopPairNetwork.hpp
---

## 問題

駅数 N と K に対し、距離がちょうど 2 の順序なし駅対が K 個となる単純連結無向道路網を一つ構成する。

## API

`PrescribedTwoHopPairNetwork::solve(n,k)` は `optional<vector<pair<int,int>>>`。駅は 0 始まり。自己辺・多重辺なし。1 駅も可。

## 計算量

出力の道路数 $M$ に対して時間・空間 $O(N+M)$。不可能な場合は $O(1)$。

## なぜ正しいか

連結なら隣接対が少なくとも $N-1$ あり、二ホップ対は高々 $(N-1)(N-2)/2$。星形なら全ての葉対が二ホップで上限を達成する。葉対に直接辺を一本加えるたび、その対のみが距離 1 になり、残りは変わらない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PrescribedTwoHopPairNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=PrescribedTwoHopPairNetwork::solve(4,2);
    assert(z && z->size()==4 && !PrescribedTwoHopPairNetwork::solve(4,4));
}
~~~
{% endraw %}
