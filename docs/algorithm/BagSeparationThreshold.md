---
title: 一方の最小値を他方の最大値以上にする最小単位変更数を求める
documentation_of: ../../daily/algorithm/BagSeparationThreshold.hpp
---

二つの整数袋の各要素に対して1ずつ増減できる。上側の袋の全値が下側の袋の全値以上になるようにする。 最小変更数と、上側を下から・下側を上から切りそろえる共通の閾値を返す。

## API

`bag_separation_threshold(upper,lower)`。符号付き32ビット。各袋100万件以下。空の袋があれば費用0。

~~~cpp
#include "daily/algorithm/BagSeparationThreshold.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{2,3},b{3,5}; assert(bag_separation_threshold(a,b).first==3);
}
~~~

## 正当性と計算量

閾値 $t$ の費用は上側で $t$ に足りない値と下側で $t$ を超える値の不足・超過の和。$t$ を1増やしたときの費用差は、両袋を合わせた $t$ 以下の個数から下側の袋数を引いたもの。従って合わせた値のうち下側の個数番目を選ぶと最小。

時間 $O(N\log N)$、空間 $O(N)$（両袋合計 $N$）。
