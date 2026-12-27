---
title: 一人がもう一人に未知の技能を少なくとも一つ教えられる順序対数を求める
documentation_of: ../../daily/algorithm/AsymmetricTeachingPairs.hpp
---

各人が習得した少数の技能の集合が与えられる。$A$ が持ち $B$ が持たない技能があれば $A$ は $B$ に教えられる。 教える側・学ぶ側を区別した人物対数を返す。

## API

`asymmetric_teaching_pairs(profiles)`。技能番号は32ビット、各人の記載は高々8個（重複は無視）。人数は32ビット以下。

~~~cpp
#include "daily/algorithm/AsymmetricTeachingPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> a{ {1},{1,2},{} }; assert(asymmetric_teaching_pairs(a)==3);
}
~~~

## 正当性と計算量

教えられない側は、教え手の技能集合が相手の部分集合のときに限る。学び手を固定し、その技能集合の全部分集合を列挙して、各集合と技能が完全一致する人数を引く。自分自身は常に引かれるため別に補正しない。

一人当たり技能数上限を $S$ として時間 $O(N2^S S\log(N+2))$、空間 $O(NS)$。
