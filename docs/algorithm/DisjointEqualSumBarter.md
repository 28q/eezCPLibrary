---
title: 同じ合計価値の二品同士を添字の重複なく交換する
documentation_of: ../../daily/algorithm/DisjointEqualSumBarter.hpp
---

整数価値の袋から、互いに共通する添字のない二品組を二つ選ぶ。組の合計価値が等しい場合だけ交換できる。 交換できる四つの異なる元添字の例を返すか、不可能と判定する。

## API

`equal_sum_barter(values)` は `optional<array<size_t,4>>`。先頭二品の価値和と末尾二品の価値和が等しい。符号付き32ビット値。値域が狭いほど多数の品に向く。

~~~cpp
#include "daily/algorithm/DisjointEqualSumBarter.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{1,2,3,4}; auto p=equal_sum_barter(a); assert(p && a[(*p)[0]]+a[(*p)[1]]==a[(*p)[2]]+a[(*p)[3]]);
}
~~~

## 正当性と計算量

同値が 4 個なら直ちに可能。同じ値の組が異なる二種類にあっても一方ずつ混ぜて可能。残りは「代表を一つずつ持つ相異なる値」と、あれば「重複した一種類の同値ペア」の候補だけ調べれば十分。各値の組は一度しか作らないため、異なる値組で同じ和を持つものは値を共有できない。和ごとの最初の組を記録し、二度目に出たらそれが証人となる。

異種数 $D$・値幅 $W$ に対し、調べる組数は異なる和の個数により $P=O(\min(D^2,W+1))$。時間 $O(N\log(D+2)+P\log(P+2))$、空間 $O(D+P)$。
