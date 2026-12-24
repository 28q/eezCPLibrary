---
title: 互いに素でない隣接二数を最小公倍数に結合する
documentation_of: ../../daily/algorithm/NoncoprimeNeighborMerges.hpp
---

正整数列 P の隣接二数を、最大公約数が 1 より大きいときに限りその最小公倍数に置き換え、Q を得る。 結合の順序と元区間。

## API

`eez::daily::noncoprime_neighbor_merges(p,q,limit)`

値 0 と不能は std::nullopt。既定 N≤240、最大 1000 を超えれば std::length_error。手数は N−M で固定。

**計算量：** 最大値 $V$ として $O(MN^2\log(V+2))$ 時間、$O(MN+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NoncoprimeNeighborMerges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> p{6,4,3,5},q{12,5};
    auto a=noncoprime_neighbor_merges(p,q);
    assert(a && a->size()==2 && a->back().result==12);
}
~~~

## 成立する理由

ある目標値の元区間に入れるのはその約数だけなので途中の LCM が目標を超えることはない。一区間で可能な結合は順序に依存せず同じ既約列に至る。実際、二つの手が離れれば交換可能、接して (a,b),(b,c) とも結合可なら先にどちらを結合しても残る二数は b の因数を共有し三数の LCM に合流する。各開始位置からスタックで正規化し、一要素になった終点を目標の分割 DP に渡す。
