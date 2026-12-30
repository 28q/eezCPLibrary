---
title: 二資源の片方の加算と辺ごとの残量消費・時間付き最短路
documentation_of: ../../daily/algorithm/TwoCurrencyCommute.hpp
---

## 問題

各道の銀貨運賃と時間、各街の定額両替にかかる時間、最初の銀貨から全都市への最小所要時間を求める。

## API

`two_currency_commute(g,exchange,start,initial,budget=5000000)` は都市ごとの最短時間、到達不能は `nullopt`を返す。

道路は有向でもよい。両替回数は任意で時間・運賃は非負。残高×都市数が状態予算を超えれば length_error。

## 計算量

H=(N−1)C+1、M は道路数。 時間 $O((N+M)H\log((N+M)H+2))$、領域 $O((N+M)H)$。

## なぜ正しいか

最大運賃を C とすると、(N−1)C 枚あれば任意の到達可能な目的地へ時間最短の単純路を追加両替なしで辿れる。これ以上の残高を区別せず、都市と残高の最短路を求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoCurrencyCommute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<CoinRoad>> g(2); g[0].push_back({1,2,1}); auto a=two_currency_commute(g,std::vector<CoinExchange>{ {1,3},{0,0} },0,0); assert(a[1]==7);
}
~~~
{% endraw %}
