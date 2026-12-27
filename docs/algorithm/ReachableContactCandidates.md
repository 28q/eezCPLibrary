---
title: 既接続と禁止相手を除いた到達圏内の新規接続候補
documentation_of: ../../daily/algorithm/ReachableContactCandidates.hpp
---

## 問題

無向の既接続ペアと新規接続を認めないペアが与えられる。各地点について、既接続網をたどって到達でき、直接には未接続で禁止でもない別地点の数を求める。

## API

`counts(n, direct, blocked)`。0 始まりの無向ペア列を渡す。重複、向きの反転、既接続と禁止の重複は一度だけ数える。自己ペアは候補から常に除く。

## 計算量

$P$ を入力ペア総数として時間 $O((N+P)\alpha(N)+P\log P)$、空間 $O(N+P)$。

## なぜ正しいか

到達可能性は既接続辺の連結成分で決まる。各頂点で成分サイズから自分を引いた後、成分内にある既接続・禁止ペアの和集合ぶんを一つずつ引く。異なる成分への禁止はもともと候補でない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ReachableContactCandidates.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=ReachableContactCandidates;std::vector<P::Edge> e{{0,1},{1,2},{2,3}},b{{0,2}};
    auto a=P::counts(4,e,b);assert(a[0]==1 && a[2]==0);
}
~~~
{% endraw %}
