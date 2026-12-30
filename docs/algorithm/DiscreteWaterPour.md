---
title: 指定始点からの左優先非増加経路上の最小値への単位加算反復
documentation_of: ../../daily/algorithm/DiscreteWaterPour.hpp
---

整数列と始点 s に対し、現在値が非増加となる隣接移動で s から左側に到達できる最小値の位置を探す。s より真に低い位置があれば最も s に近い最小位置へ1を加える。なければ同様に右を調べ、左右ともなければ s に1を加える。指定回数後の列を求める。 最終高さの列。

## API

`eez::daily::discrete_water_pour(p,source,volume,budget)`

流れる途中で登れない。一方で低い地点が複数並ぶならその方向で注水点に最も近い最小地点に止まる。下れる場所がなければ注水点に止まる。予算超過は std::length_error、既定 200 万滴。

**計算量：** 水滴数 $V$ として $O((N+V)\log(N+2))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DiscreteWaterPour.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,0,0,2};
    auto a=discrete_water_pour(p,3,1);
    assert(a && (*a)[2]==1 && (*a)[1]==0);
}
~~~

## 成立する理由

各隣接辺の上り・下りを二つの順序集合で管理する。左へ届く限界は直前の下り辺の右、そこで最小の台地の右端は範囲内最初の上り辺。左に下れなければ対称に右を調べる。停止点を 1 上げると変わるのは両隣の二辺だけ。
