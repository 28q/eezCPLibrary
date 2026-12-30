---
title: 現在値未満の要素の吸収と回数制限付き倍増による最大選択数
documentation_of: ../../daily/algorithm/LimitedGrowthMultipliers.hpp
---

自分より厳密に小さい強さ $x$ の粒は吸収でき、強さが $\lfloor x/2\rfloor$ 増える。途中で強さを 2 倍にする薬を二つ、3 倍にする薬を一つ、それぞれ高々一度使える。 初期の強さから吸収可能な最大個数を求める。

## API

`max_three_boost_absorptions(initial,masses)`。各強さは非負32ビット。薬は使い切る必要がない。

~~~cpp
#include "daily/algorithm/LimitedGrowthMultipliers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,8,60}; assert(max_three_boost_absorptions(2,a)==2);
}
~~~

## 正当性と計算量

小さい粒から先に取れるし、吸収して強さが減ることはない。そのため薬の順序を固定したとき、吸収できる粒があるのに薬を先に使う必要はない。吸収後に倍増すれば新たに増えた強さも倍増する。詰まったときだけ次の薬を使い、3 倍薬を置く三通りを全て比較する。

時間 $O(N\log N)$、追加空間 $O(N)$。
