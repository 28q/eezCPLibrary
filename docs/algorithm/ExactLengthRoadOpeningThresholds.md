---
title: 有向辺追加列でちょうど K 歩で到達可能となる最早時刻
documentation_of: ../../daily/algorithm/ExactLengthRoadOpeningThresholds.hpp
---

## 問題

有向辺を順に追加する。ちょうど指定歩数で始点から各頂点へ到達できる最初の追加時刻を求める。

## API

`first(n,arcs,source,length)`。有向辺を 1 始まりの時刻順に指定。$L=0$ は始点のみ時刻0。

## 計算量

時間 $O(M+N^3\log L)$（$L<2$ の場合は $O(M+N^2)$）、空間 $O(N^2)$。

## なぜ正しいか

行程の使用可能時刻はその辺の開通時刻の最大値。二つの部分行程をつなぐと最大、複数行程から選ぶと最小を取る。この積で距離一歩の表を二乗し、指定長を二進展開して始点ベクトルに適用する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExactLengthRoadOpeningThresholds.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((ExactLengthRoadOpeningThresholds::first(3,{{1,2},{0,1}},0,2)==std::vector<int>{-1,-1,2}));
}
~~~
{% endraw %}
