---
title: 木の路線ラベルの排他的論理和を全駅対で集計
documentation_of: ../../daily/algorithm/TreeRouteXorPairProfile.hpp
---

## 問題

各辺に非負整数ラベルがある木が与えられる。全ての順序なし駅対の経路ラベル XOR について、各ビットが立つ対数と XOR 値の総和の剰余を求める。

## API

`profile(parent, label)` に根で `-1` の親と、各非根駅から親への辺ラベル（64 ビット）を渡す。`Result.one_pairs[bit]` は該当対数、`Result.sum_mod(m)` は正の 32 ビット法での総和。根のラベルは無視する。

## 計算量

幅を $B=64$ として時間 $O(NB)$、空間 $O(N+B)$。

## なぜ正しいか

根から $v$ までのラベル XOR を $x_v$ とすると、二駅間の XOR は $x_u\mathbin{\mathrm{xor}}x_v$。根から共通の部分が二回現れて消えるためである。ビットごとに一の駅を $c$ 個とすれば、そのビットが立つ順序なし対は $c(N-c)$ 個である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeRouteXorPairProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0};std::vector<std::uint64_t> w{0,1,3};
    auto a=TreeRouteXorPairProfile::profile(p,w);assert(a.one_pairs[0]==2 && a.sum_mod(100)==6);
}
~~~
{% endraw %}
