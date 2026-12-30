---
title: 各種類から一つずつ選ぶ共通整数区間の最大マッチング（90〜110%）
documentation_of: ../../daily/algorithm/PortionedPackageKits.hpp
---

一人分に必要な各材料の重量と、材料別の不可分な袋の重さが与えられる。キットは各材料を未使用の 1 袋ずつ選び、同じ正整数 $s$ 人分の規定量の 90% 以上 110% 以下に収める。 互いに袋を共有しないキットの最大個数を求める。

## API

`portion_kits(recipe,packages)` は最大個数。規定量は正、袋の重さは非負32ビット。材料数 0・長さ不一致は不正。

~~~cpp
#include "daily/algorithm/PortionedPackageKits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> r{100,50}; std::vector<std::vector<std::uint32_t>> q{ {90,220},{55,95} };
    assert(portion_kits(r,q)==2);
}
~~~

## 正当性と計算量

各袋は許容人数区間 $[\lceil10v/(11r)\rceil,\lfloor10v/(9r)\rfloor]$ を持つ。材料ごとに袋を重量順にすると両端とも単調である。各列の先頭の下限の最大を $s$ とする。上限が $s$ 未満の袋は、$s$ を強制する列の残りのどの袋とも使えず捨ててよい。全列が $s$ を含めたら先頭を組む。任意の最適キット集合を人数順に並べ、各材料の使用袋も重量順に付け直せる（逆転する 2 袋は区間の端の単調性により交換可）。最初のキットを先頭袋で置き換えても後続の袋は失われない。

材料数 $K$、袋の総数 $T$ として時間 $O(T\log T+KT+K)$、空間 $O(T+K)$。
