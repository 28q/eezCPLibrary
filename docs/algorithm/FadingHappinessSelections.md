---
title: 一人選ぶたび未選択全員の得点が下がるとき、選択得点の合計を最大化する
documentation_of: ../../daily/algorithm/FadingHappinessSelections.hpp
---

各人には非負の初期得点がある。一人を選ぶと現在の得点を獲得し、残り全員の得点は共通量 $d$ 減るが0未満にならない。 ちょうど $K$ 人を選ぶときの最大合計と、その順序を返す。

## API

`fading_happiness_selections(scores,k,decay=1)`。得点と減少量は非負32ビット、人数32ビット以下。$K>N$ は例外。

~~~cpp
#include "daily/algorithm/FadingHappinessSelections.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,1,2}; auto v=fading_happiness_selections(a,2); assert(v.total==4 && v.order[0]==0);
}
~~~

## 正当性と計算量

各固定時刻で初期値が大きいほど得点は劣らず、上位 $K$ 人を選べる。大きい値を早く選ぶ順と逆順の比較に注意が必要で、二つとも正なら合計は同じ、小さい方だけ0になりうる場合は大きい方を先にすると損失が減る。降順に並べて $i$ 番目に $\max(0,h_i-id)$ を足す。

時間 $O(N\log N)$、空間 $O(N)$。
