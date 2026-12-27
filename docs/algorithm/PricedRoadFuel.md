---
title: 道沿いで安い給油所を選び容量内で全行程を走る
documentation_of: ../../daily/algorithm/PricedRoadFuel.hpp
---

## 問題

道路上の給油所位置・単価、タンク容量、初期燃料と終点が与えられる。距離1につき1消費し、各駅で任意量を購入して目的地へ着く最小費用を求める。

## API

`priced_road_fuel(goal,cap,initial,stations)` は最小費用・各購入駅と購入量を返す。

各位置、価格、購入量は uint32_t。初期燃料は容量以下。同じ位置の複数駅では最安を使う。到達不能なら nullopt。購入回数ではなく合計金額を最小化する。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

先の同額以下の駅へ届くなら、今はその駅までの分だけ用意するのが十分。届く範囲に安い駅がなければ、容量または残り行程まで満たして先の高い購入を置き換えられる。次に同額以下の駅は単調スタックでまとめて求める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PricedRoadFuel.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> s{std::pair{0u,5u},std::pair{3u,1u}};
    auto p=priced_road_fuel(7,5,0,s);assert(p && p->cost==19);
}
~~~
{% endraw %}
