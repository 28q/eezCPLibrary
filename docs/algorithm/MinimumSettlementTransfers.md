---
title: 任意二要素間の移送による全残高零化の最少操作数
documentation_of: ../../daily/algorithm/MinimumSettlementTransfers.hpp
---

## 問題

非負の初期残高 $P$ と目標残高 $Q$ が与えられる。任意の相手への正額振替を繰り返し、途中も残高を負にせず $Q$ を作る最少回数と手順を求める。

## API

`minimum_settlement_transfers(p,q)` は最少振替回数の送金手順を返す。

各残高は uint32_t。差額0の口座を除いた数が20を超え、かつ合計が整合する場合は length_error。総額不一致は nullopt。結果は (from,to,amount)。実金融の決済APIではない。

## 計算量

$D$ は非零差額の数（20以下）、$N$ は全口座数。 時間 $O(N+D2^D)$、領域 $O(N+2^D)$。

## なぜ正しいか

振替グラフの各連結成分は差額和が0。非零差額口座を Z 個の零和グループに分割すると、各グループで余剰と不足を順次突き合わせ、高々 D−Z 回で精算できる。逆に成分をつなぐだけでこの回数は必要。部分集合DPで並べたときの零和接頭辞数を最大化すれば最適な分割が求まる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumSettlementTransfers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> p{6,1,0}, q{0,3,4};
    auto plan=minimum_settlement_transfers(p,q);assert(plan && plan->size()==2);
}
~~~
{% endraw %}
