---
title: 頂点で一定量を自由加算・辺で残量を消費する最少加算回数経路
documentation_of: ../../daily/algorithm/WorkFundedDirectedItinerary.hpp
---

## 問題

各駅の一回当たりの収入、片道の運賃、初期所持金が与えられる。今いる駅で何度でも働けるとき、指定した二駅間を移動するのに必要な最少勤務回数を求める。

## API

`minimum(pay, flights, source, target, initial)`。駅ごとの正の勤務収入、`Flight{from,to,fare}` を渡す。金額は非負 32 ビット。状態数が $N^2$ のため小中規模の網向け。

## 計算量

時間 $O((N^2+NM)\log(N+M))$、状態表 $O(N^2)$、道路・優先キューを含む空間 $O(N^2+NM)$。

## なぜ正しいか

通過した駅で過去に必要なだけ働いたことにできるため、運賃不足分は既訪最大収入の駅で補うのが最適。現在駅とその最高収入駅を状態にし、必要な分だけ事後計上する。少ない勤務回数を優先し、同数なら多い所持金を優先する。一回でも働いた状態の余剰は最高収入未満であり、同状態でより少ない回数の解は必要なら一回働いて差を埋められる。勤務なしの遷移では所持金は増えないため、この順の Dijkstra 探索ができる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WorkFundedDirectedItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=WorkFundedDirectedItinerary;std::vector<std::uint32_t>p{2,10,1};std::vector<P::Flight>e{{0,1,3},{1,2,11}};
    assert(P::minimum(p,e,0,2,0)==3);
}
~~~
{% endraw %}
