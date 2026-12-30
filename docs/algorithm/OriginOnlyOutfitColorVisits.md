---
title: 原点でのみラベルを変更できる一次元 K 点訪問最短距離
documentation_of: ../../daily/algorithm/OriginOnlyOutfitColorVisits.hpp
---

## 問題

非負の位置と必要装備の色が各訪問先に指定される。装備交換は原点だけで可能。原点発・帰還不要で、指定個数の訪問先を完了する最短移動距離を求める。

## API

`OriginOnlyOutfitColorVisits::minimum(stops,k)` に `Stop{position,color}` を渡す。位置と $K$ は非負で $K\le N$、同位置の異なるデータは別訪問先。一度の訪問中に同色の複数地点を回収できる。

## 計算量

時間 $O(N\log N+NK)$、空間 $O(N+K)$。

## なぜ正しいか

同じ色で $j$ 個回る最短行程は原点からその色の $j$ 番目の位置まで進めばよい。一色を何度も出発する利点はない。色ごとに個数を分配する DP で、すべて往復する状態と、最後の一色を片道にした状態を区別する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OriginOnlyOutfitColorVisits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=OriginOnlyOutfitColorVisits;
    std::vector<P::Stop> v{{1,1},{3,1},{2,2}};
    assert(P::minimum(v,3)==7);
}
~~~
{% endraw %}
