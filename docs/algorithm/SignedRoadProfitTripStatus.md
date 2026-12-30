---
title: 逆方向の重みが符号反転するグラフの最大歩道和と無限判定
documentation_of: ../../daily/algorithm/SignedRoadProfitTripStatus.hpp
---

## 問題

方向により金額の符号が反転する道路網で、辺を何度も使えるときの二駅間最大収益を、到達不能・有限値・上限なしに区別して求める。

## API

`SignedRoadProfitTrips(n, roads)` は `(from,to,amount)` の道路を受け取る。`query(s,t)` の `state` が `finite` の場合に限り `profit` が答え。自己ループや並行辺も扱う。

## 計算量

構築時間・空間 $O(N+M)$、1 問い合わせ $O(1)$。

## なぜ正しいか

成分の基準駅から各駅までの累積金額を割り当てる。全道路が割り当てと一致すれば、旅程の金額は始終点の差に望遠和で等しい。一致しない道路があれば非零の閉路があり、往復の向きを選んで正の利益を何度でも得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SignedRoadProfitTripStatus.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    SignedRoadProfitTrips t(4,{{0,1,3},{1,2,-1}});
    assert(t.query(0,2).profit==2 && t.query(0,3).state==SignedTripState::unreachable);
}
~~~
{% endraw %}
