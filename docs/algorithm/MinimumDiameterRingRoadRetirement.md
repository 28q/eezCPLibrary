---
title: 一閉路網から一本道路を外した後の直径を最小化
documentation_of: ../../daily/algorithm/MinimumDiameterRingRoadRetirement.hpp
---

## 問題

連結で頂点と道路の個数が等しい重み付き無向網が与えられる。連結を保って一本道路を外した後の最大駅間距離が最小となる除去辺と直径を求める。

## API

`MinimumDiameterRingRoadRetirement::best(n,edges)` は `{road,diameter}`。`Road{u,v,length}` は無向、長さは `uint32_t`。頂点数と辺数が等しい連結網。自己ループや二重辺で構成される閉路にも対応する。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

葉を順に除いて各閉路駅の枝の最大高さと枝内直径を求める。閉路を一辺で切ると、残る閉路駅は一本道になる。連続区間ごとに長さ、両端から最遠の距離、内部の最大距離を持つ。隣接区間を結ぶと、両区間をまたぐ道の最大値は両方の最遠距離と連結辺長の和。前後の区間をそれぞれ一度集計すれば、全切断候補を定数時間ずつで比較できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumDiameterRingRoadRetirement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=MinimumDiameterRingRoadRetirement;
    std::vector<R::Road> e{{0,1,9},{1,2,2},{2,0,1}};
    auto z=R::best(3,e);
    assert(z.road==0 && z.diameter==3);
}
~~~
{% endraw %}
