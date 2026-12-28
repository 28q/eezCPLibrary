---
title: 各地域に専用窓口を割り当て、最も混む窓口の担当人数を最小化する
documentation_of: ../../daily/algorithm/HomogeneousDistrictBooths.hpp
---

各地域に最低一窓口を配る。窓口は一地域専用だが、同じ地域の人は複数の窓口に分けられる。 最大一窓口当たり人数の最小値を返す。窓口不足は解なし。

## API

`homogeneous_district_booths(population,booths)`。地域100万以下。地域が無い場合は窓口0の場合に限り0。

~~~cpp
#include "daily/algorithm/HomogeneousDistrictBooths.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{8,3};assert(homogeneous_district_booths(a,4)==3);
}
~~~

## 正当性と計算量

上限 $L$ に対する各地域の必要窓口は人口を $L$ で切り上げて割った値と1の大きい方。この合計を総窓口数以下にできるかは単調なので二分探索する。

時間 $O(N\log(V+2))$、空間 $O(1)$。$V$ は最大人口。
