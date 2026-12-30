---
title: 一要素を追加して全要素をペアにする絶対差総和最小化
documentation_of: ../../daily/algorithm/GuestHeightPairing.hpp
---

奇数人の身長とゲスト候補の身長が与えられる。候補から 1 人を選び、全員を 2 人組にする。 組内の身長差の合計が最小となる値とゲストの添字を求める。

## API

`best_guest_height_pair(heights,guests)` は `(合計差,ゲストの元添字)`。身長は符号付き32ビット、既参加者は奇数人、ゲストなしは `nullopt`。

~~~cpp
#include "daily/algorithm/GuestHeightPairing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{1,5,10},g{7,2}; auto s=best_guest_height_pair(a,g); assert(s && s->first==6 && s->second==1);
}
~~~

## 正当性と計算量

整列後は隣同士を組にすればよい。各隣接切れ目をまたぐペア数の偶奇は左側人数の偶奇で決まり、隣同士のペアはすべての切れ目で最小数を同時達成する。ゲストを入れる位置を二分探索すると、その相方と左右の偶数長部分が決まる。左右のペア差和は前後からあらかじめ計算する。

人数 $N$・候補数 $M$ に対し時間 $O((N+M)\log(N+2))$、空間 $O(N)$。
