---
title: 要素削除と個別上限付き単位加算で平均値を最大化
documentation_of: ../../daily/algorithm/RemoveOrTrainAverage.hpp
---

一操作で一人を除外するか、残す人一人の能力を1上げる。一人の上昇量に共通の上限があり、総操作予算内で少なくとも一人を残す。 達成できる最高平均を正確な分数で、除外人数とともに返す。

## API

`remove_or_train_average(values,cap,budget)`。1〜10万人、能力・個人上限は $10^8$ 以下、操作予算は $10^9$ 以下。

~~~cpp
#include "daily/algorithm/RemoveOrTrainAverage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,9}; auto p=remove_or_train_average(a,3,2); assert(p.numerator==10 && p.denominator==1);
}
~~~

## 正当性と計算量

除外人数を決めると低い能力から除外するのが最適。残予算と個人上限の残人数倍の小さい方が、そのまま能力総和の上昇量。能力を整列して除外人数ごとに正確な有理数比較を行う。

時間 $O(N\log N)$、空間 $O(N)$。
