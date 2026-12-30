---
title: 木の葉追加と現時点の部分木加算の全操作後の頂点値
documentation_of: ../../daily/algorithm/GrowingTreeSubtreeCredits.hpp
---

## 問題

初期は一駅。新駅を葉として加えるか、指定駅の現時点の部分木に得点を配る。全操作後の各駅の得点を求める。

## API

`balances(events)`。最初は駅 0。`Event::leaf(v)` は新しい子、`Event::add(v,x)` は現時点の部分木に加算。

## 計算量

時間 $O(N+Q\log N)$（$N=1$ なら $O(Q)$）、空間 $O(N+Q)$。

## なぜ正しいか

最終の木で部分木を区間に写し、逆順に操作を読む。駅の誕生を読む瞬間にその位置で加算総額を調べると、その駅の新設後に配られた分だけを含む。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GrowingTreeSubtreeCredits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using G=GrowingTreeSubtreeCredits;
    using E=G::Event;
    assert((G::balances({E::add(0,3),E::leaf(0),E::add(0,-1)})==std::vector<std::int64_t>{2,-1}));
}
~~~
{% endraw %}
