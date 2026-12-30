---
title: 二指定頂点の次数上限付き全域木の構成
documentation_of: ../../daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp
---

## 問題

無向道路網と異なる二駅に次数上限が与えられる。全駅をつなぎ二駅の制限を満たす全域木を一つ求める。

## API

`TwoHubDegreeBudgetRoadTree::solve(n, edges, s, t, ds, dt)` は `optional<vector<int>>`。二駅は異なり、駅・道路は 0 始まり。自己辺は採用しない。不可能なら空の optional。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

二駅を除いた各成分内は全域木を取る。一方としか隣接しない成分は接続先が確定。両駅に隣接する成分があれば一つで二駅をつなぎ、残りを各予算の範囲で振り分ける。二駅を直接結ぶ代わりに両隣接成分を橋渡しに使うと必要な接続辺が一本減り、各駅の上限を悪化させない。そうした成分がなければ直結辺が必須。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoHubDegreeBudgetRoadTree.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2},{0,2}};
    auto r=TwoHubDegreeBudgetRoadTree::solve(3,e,0,2,1,1);
    assert(r && r->size()==2);
}
~~~
{% endraw %}
