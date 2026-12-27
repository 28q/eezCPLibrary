---
title: 三部門から一社ずつ、三つの相互提携条件を満たす最安の組を選ぶ
documentation_of: ../../daily/algorithm/ThreeVendorCompatibilityPackage.hpp
---

三部門の各業者には料金がある。第一・第二、第二・第三、第三・第一の組ごとに提携可否表が与えられる。 全三対が提携する組で料金合計最小の三社を返す。ないときは解なし、同額なら添字辞書順。

## API

`three_vendor_compatibility_package(prices,allowed)`。各配列の要素は3部門。allowed[t][i][j]は部門tから次の部門への0/1。

~~~cpp
#include "daily/algorithm/ThreeVendorCompatibilityPackage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::vector<std::uint32_t>,3> p;for(auto& row:p)row={4};std::array<std::vector<std::vector<std::uint8_t>>,3> c;for(auto& t:c)t={ {1} };assert(three_vendor_compatibility_package(p,c)->price==12);
}
~~~

## 正当性と計算量

三社の選択が実現可能であることと、巡回的な三つの表が全て可であることは同値。添字辞書順に全候補を調べて、料金が厳密に下がる候補だけに更新する。

部門人数 $A,B,C$ に対し時間 $O(A+B+C+AB+BC+CA+ABC)$、追加空間 $O(1)$。
