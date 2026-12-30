---
title: DFS番号区間内の葉への木最短距離クエリ
documentation_of: ../../daily/algorithm/PreorderBandNearestLeaf.hpp
---

## 問題

重み付き木と駅・範囲の問い合わせに対し、指定駅から深さ優先番号が範囲内の葉までの最短距離を求める。

## API

`preorder_band_nearest_leaf(parent, length, queries)`。`query=(駅, l, r)` の範囲は子の番号昇順の DFS 初訪問順における半開区間 $[l,r)$。葉は子のない駅。根が唯一の駅なら根も葉。

## 計算量

時間 $O((N+Q)\log N)$、空間 $O(N+Q)$。

## なぜ正しいか

現在の駅から全葉までの距離を DFS 番号順に保持する。親から子へ移ると、その子の部分木の葉への距離は辺長だけ減り、それ以外では同じだけ増える。部分木は番号の連続区間なので、区間加算と区間最小で距離と駅を同時に求められる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PreorderBandNearestLeaf.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=preorder_band_nearest_leaf({-1,0,0},{0,2,6},{{1,2,3},{0,0,1}});
    assert(r[0] && r[0]->first==8 && r[0]->second==2 && !r[1]);
}
~~~
{% endraw %}
