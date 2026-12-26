---
title: 共通の好物が一つもない二人の組を数える
documentation_of: ../../daily/algorithm/DisjointPreferencePairCount.hpp
---

各人が相異なる五つの好物ラベルを持つ。異なる二人の好物集合に共通要素がなければ、その二人を一組として選べる。 選べる順序なしペアの個数を求める。

## API

`disjoint_five_preference_pairs(lists)`。要素は `array<uint32_t,5>` で行内重複は不正。人数は $2^{32}-1$ 以下。

~~~cpp
#include "daily/algorithm/DisjointPreferencePairCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,5>> f{ {0,1,2,3,4},{5,6,7,8,9},{4,10,11,12,13} }; assert(disjoint_five_preference_pairs(f)==2);
}
~~~

## 正当性と計算量

一人ずつ追加する。現在の人と既出の人が共有する各ラベルの事象に包除原理を適用する。各非空部分集合を過去に包含した人数を記録すれば、共通ラベルが一つ以上ある人数が求まる。部分集合は5枠のうち何枠有効かも鍵に含め、ラベル値 0 も正しく扱う。

時間 $O(2^5 N\log(N+2))$、空間 $O(2^5N)$。ラベル数は各人固定の5個である。
