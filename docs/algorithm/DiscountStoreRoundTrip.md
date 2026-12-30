---
title: 初回頂点利得と辺費用の差を最大化する閉歩道
documentation_of: ../../daily/algorithm/DiscountStoreRoundTrip.hpp
---

## 問題

道路費と各店の一度限りの割引額が与えられる。自宅発着の買い回りで、適用した割引合計と道路費の差を最大化する。

## API

`maximum(n, roads, home, deals)`。`Road{u,v,cost}` は双方向、`Deal{store,saving}` の同じ店舗の割引は合算する。金額は同一の整数単位で非負。自宅以外の割引店舗は 18 店以下。

## 計算量

割引店舗数 $K$、道路数 $M$ に対し時間 $O((K+1)(N+M)\log(N+M)+2^K K^2)$、空間 $O(N+M+2^K K)$。

## なぜ正しいか

自宅と各店の間を最短距離に置き換え、選んだ店舗集合と最後の店舗ごとの最少費用を求める。帰路を加えた費用を割引合計から引く。最短路が別の店を通った場合、その店を明示的に挿入しても移動費は増えない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DiscountStoreRoundTrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R = DiscountStoreRoundTrip;
    assert(R::maximum(2,{{0,1,8}},0,{{1,10},{1,9}}) == 3);
}
~~~
{% endraw %}
