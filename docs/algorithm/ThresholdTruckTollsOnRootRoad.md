---
title: 積載量を閾値として帰路にかかる通行料の最大公約数
documentation_of: ../../daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp
---

## 問題

根付き木の道路に重量制限と通行料がある。各注文は指定駅から根へ戻り、積載量が制限以上の道路で通行料を支払う。各注文の料金の最大公約数を求める。

## API

`ThresholdTruckTollsOnRootRoad::answer(parent,limit,toll,orders)`。各親辺に `uint32_t` の荷重閾値・`uint64_t` の通行料を指定。注文は `Order{station,weight}`。根の親は `-1`、根の閾値・料金は 0。

## 計算量

時間 $O((N+Q)\log(N+Q))$、空間 $O(N+Q)$。料金は固定幅 64 bit とする。

## なぜ正しいか

出発駅から根へ通る道路は、その下端の部分木に出発駅が含まれる場合だけである。閾値を昇順にして道路を有効にし、DFS 順で部分木となる区間に料金を GCD 更新する。注文の一駅だけを点照会すれば、その駅を覆う区間の料金の GCD が得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ThresholdTruckTollsOnRootRoad.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using T=ThresholdTruckTollsOnRootRoad;
    std::vector<int> p{-1,0,1};
    std::vector<std::uint32_t> l{0,3,3};
    std::vector<std::uint64_t> a{0,6,10};
    std::vector<T::Order> q{{2,2},{2,3}};
    assert(T::answer(p,l,a,q)==std::vector<std::uint64_t>({0,2}));
}
~~~
{% endraw %}
