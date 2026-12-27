---
title: 人数と最小能力の積が各自の目標を満たす、重ならない二チームを構成する
documentation_of: ../../daily/algorithm/TwoMinimumCapacityGroups.hpp
---

正の能力を持つ人を一人一チームまで割り当てる。各チームの能力は人数と最小個人能力の積。二つの別々の下限を両方満たす。 可能なら二つの非空チームの元添字を返す。使わない人を許す。

## API

`two_minimum_capacity_groups(capacities,x,y)`。32ビット能力、64ビット目標、人数100万以下。

~~~cpp
#include "daily/algorithm/TwoMinimumCapacityGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{10,4,4}; auto p=two_minimum_capacity_groups(a,8,8); assert(p && (*p)[0].size()+(*p)[1].size()==3);
}
~~~

## 正当性と計算量

能力を降順にする。ある実現解でチームの最小能力が大きい方を先に置くと、同じ人数の先頭二ブロックでも各下限を保てる。先のブロックはその下限を達成できる最小人数で打ち切ってよい。その分だけ次のブロックを強い人から始められる。二通りのチーム順を試す。

時間 $O(N\log N)$、空間 $O(N)$。
