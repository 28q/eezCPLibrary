---
title: 頂点の異色端点を一様完全マッチングしたグラフの連結成分数期待値
documentation_of: ../../daily/algorithm/RandomTerminalPairingComponentMean.hpp
---

## 問題

駅に付いた赤端子と青端子を一様な全単射で結ぶ。同じ駅同士も結べるとき、出来た無向網の連結成分数の期待値を求める。

## API

`RandomTerminalPairingComponentMean::solve(n,red,blue)`。各端子の所属駅を 0 始まりで渡す。両色同数、駅は最大17、端子対数は法未満。空の端子・孤立駅も可。各端子は区別する。

## 計算量

$N$ 駅、各色 $M$ 端子で時間 $O(3^N+M)$、空間 $O(2^N+M)$。

## なぜ正しいか

駅集合 $S$ 内で全端子を対にできる総数 $A(S)$ は両色の本数が等しければその階乗、他は 0。集合の最小駅が属す真部分成分 $T$ を分類し、$C(S)=A(S)-\sum C(T)A(S\setminus T)$ で連結な対応数を数える。$S$ が全体の一成分となる確率 $C(S)A(\bar S)/M!$ を、非空集合について足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RandomTerminalPairingComponentMean.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<int> red{0,1},blue{0,1};
    assert(RandomTerminalPairingComponentMean::solve(2,red,blue)==499122178);
}
~~~
{% endraw %}
