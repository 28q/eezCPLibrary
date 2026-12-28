---
title: 駅対別に非空行程の個数と無限になる対を分類
documentation_of: ../../daily/algorithm/UnrestrictedRoadWalkCounts.hpp
---

## 問題

有向道路網上で辺を一本以上使う行程を数える。すべての始終点対について、行程数が有限か無限か、および有限なら指定した法での余りを求める。

## API

`table(n, arcs, mod)`。有向平行辺は区別する。`Cell{infinite,count}` を始終点別に返す。非空行程のみで、`count` は有限時における正の `mod` での剰余。自己ループを許す。

## 計算量

時間 $O(N^3+N(N+M))$、空間 $O(N^2+M)$。

## なぜ正しいか

行程数が無限なのは、始点から到達できて終点に到達できる閉路がある場合に限る。他の対の行程は閉路上の頂点を含まないので、それらを除いた DAG のトポロジカル順に初期値 1 から伝播する。空行程は答えから除外する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UnrestrictedRoadWalkCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using W=UnrestrictedRoadWalkCounts;
    auto a=W::table(3,{{0,1},{0,1},{2,2}},100);
    assert(a[0][1].count==2 && !a[0][1].infinite && a[2][2].infinite);
}
~~~
{% endraw %}
