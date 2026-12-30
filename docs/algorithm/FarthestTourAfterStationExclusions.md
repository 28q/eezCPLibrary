---
title: 木で指定頂点集合を除外した最遠頂点距離クエリ
documentation_of: ../../daily/algorithm/FarthestTourAfterStationExclusions.hpp
---

## 問題

木の各照会で指定した駅群を一時閉鎖する。閉鎖されない出発駅から到達可能な駅までの最長距離とその終点を返す。

## API

`FarthestTourAfterStationExclusions(parent)` を一度構築。`query(s, blocked)` は `Result{distance,station}` を返す。駅は 0 始まり。出発駅の閉鎖は例外、重複閉鎖は可。各照会の終了時に閉鎖は解除される。

## 計算量

構築 $O(N\log N)$ 時間・空間。閉鎖駅 $K$ 個の照会は $O((K+1)\log^2 N+K\log(K+1))$ 時間、作業空間 $O(K)$。

## なぜ正しいか

出発駅の閉鎖祖先があれば一番深いものを選び、その直下の出発駅側部分木に範囲を限る。残る閉鎖点の部分木区間を除いた DFS 区間から到達可能な駅が得られる。任意の駅集合に対してその直径の両端のどちらかが出発駅から最遠であり、集合の併合後の直径も二組の端点から求まる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FarthestTourAfterStationExclusions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    FarthestTourAfterStationExclusions f(std::vector<int>{-1,0,1,1,0});
    assert(f.query(2,std::vector<int>{1}).distance==0);
    assert(f.query(3,std::vector<int>{4}).distance==2);
}
~~~
{% endraw %}
