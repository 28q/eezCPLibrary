---
title: 等面積分割の色ごとの面積と連結成分数を検算する
documentation_of: ../../daily/algorithm/EqualConnectedDistricts.hpp
---

各セルに地区番号が付いた格子を与える。指定数の全地区が同じ面積を持ち、それぞれ四近傍で連結か検査し、不正な地区を特定する。

## API

`equal_connected_districts(labels,k)`。ラベルは0以上k未満。空地区は非連結。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualConnectedDistricts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(2,std::vector<int>(2)); a[1][0]=a[1][1]=1; auto z=equal_connected_districts(a,2); assert(z.equal_connected);
}
~~~
{% endraw %}

## 正当性

各未訪問セルで同じ地区だけをたどる探索を一度開始する。開始回数はその地区の成分数、訪問セル数は面積であり、両方の条件はこれらの比較に等しい。

## 計算量・制約

時間・空間 $O(HW+K)$。
