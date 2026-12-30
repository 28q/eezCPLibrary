---
title: 木距離が k 以上の頂点対を辺とするグラフの全 k の連結成分数
documentation_of: ../../daily/algorithm/FarNeighborConnectivityProfile.hpp
---

## 問題

木の距離が $k$ 以上の駅対だけを結んだ網を考える。すべての $k=1,\ldots,N$ について連結成分数を求める。

## API

`FarNeighborConnectivityProfile::counts(parent)` は長さ $N$ の配列を返す。要素 `k-1` は距離下限 $k$ の答え。親は 0 始まりで根だけ `-1`。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

木の直径端を $a,b$ とすると各駅の遠心距離は両端までの距離の大きい方。閾値以上の遠心距離を持つ駅は $a$ か $b$ に直接つながり、こうした駅があれば $a,b$ 相互にも辺がある。他の駅は孤立する。遠心距離の度数を累積して全閾値を処理する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FarNeighborConnectivityProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1,2};
    assert(FarNeighborConnectivityProfile::counts(p)==std::vector<int>({1,1,3,4}));
}
~~~
{% endraw %}
