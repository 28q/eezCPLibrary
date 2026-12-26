---
title: 始終点を自由に選び指定都市をすべて通る最短の訪問列
documentation_of: ../../daily/algorithm/FreeEndpointRequiredCityTour.hpp
---

## 問題

無向網で必須都市をすべて一度以上通過する最短歩道の長さと必須都市の訪問順を返す。

## API

`required_city_tour(n,roads,required)` は `(距離,指定都市の訪問を組み立てる順)`。順の連続要素は最短路でつなぐ。途中で後の指定都市を先に通ることもある。空集合なら距離 0、到達不能は `nullopt`。重複除去後の必須数は最大 20。

## 計算量

指定数 $K$ に対し時間 $O(K(N+M)+2^K K^2)$、空間 $O(N+M+2^K K)$。

## なぜ正しいか

必須都市間の最短距離を BFS で算出する。どんな訪問歩道も必須都市を初めて訪れた順序の区間を最短路に短縮でき、逆に任意順序を最短路で結べば条件を満たす。訪問済み集合・最後の指定都市の DP を全始点 0 で開始する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FreeEndpointRequiredCityTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>>e{{0,1},{1,2},{1,3}};std::vector<int>k{0,2,3};
    assert(required_city_tour(4,e,k)->first==4);
}
~~~
{% endraw %}
