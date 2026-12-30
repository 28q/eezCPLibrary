---
title: 始点終点間の経路数を M にする N 頂点DAG構成
documentation_of: ../../daily/algorithm/ExactSlidingRouteCountNetwork.hpp
---

## 問題

頂点数 $N$ と希望する始終点経路数 $M$ が与えられる。平行辺のない有向非巡回網で経路数をちょうど $M$ にする構成を求める。

## API

`ExactSlidingRouteCountNetwork::build(n,m)` は 0 始まりの辺列を返す。頂点は $2\le N\le66$、希望数は `uint64_t`。0 から $N-1$ への経路を数え、$M=0$ も許す。

## 計算量

時間・出力空間ともに $O(N^2)$。

## なぜ正しいか

始点以外を番号昇順の完全 DAG にする。各中間駅から終点への道数は 1, 2, 4, … になるため、始点の辺で希望数の二進表示を選べる。最大 $2^{N-2}$ に等しい場合だけ始点をすべてに結ぶ。任意の経路は中間点の部分集合で決まるのでこれを超えられない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExactSlidingRouteCountNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto e=ExactSlidingRouteCountNetwork::build(4,3);
    assert(e && !ExactSlidingRouteCountNetwork::build(4,5));
}
~~~
{% endraw %}
