---
title: 大小条件が混在する二列間の最大マッチング
documentation_of: ../../daily/algorithm/TwoRuleCardDuel.hpp
---

各位置 $i$ の値 $b_i$ と不等号の向きが与えられる。同数の値からなる列 $A$ の要素を重複なく各位置に割り当てる。厳密な大小条件が満たされた位置を数える。 条件を満たす位置数の最大値と割当を求める。

## API

`high_low_card_duels(high_rounds,low_rounds,hand)` は勝数と手札の元添字（大札ラウンド順、その後小札ラウンド順）。ラウンド数不一致は不正。重複値可。

~~~cpp
#include "daily/algorithm/TwoRuleCardDuel.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{3,7},b{2,6},h{1,4,5,8}; auto p=high_low_card_duels(a,b,h); assert(p.wins==4);
}
~~~

## 正当性と計算量

大を出すラウンドには手札の大きい側を割り当ててよい。大小ラウンドで割当が逆なら、入れ替えるだけでどちらも悪化しない。各群では易しい相手から、勝てる最も弱いカードを貪欲に対応させる。この交換により後の難しい相手に必要な札を温存できる。残ったカードは負けるラウンドへ任意に配ってよい。

総ラウンド数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
