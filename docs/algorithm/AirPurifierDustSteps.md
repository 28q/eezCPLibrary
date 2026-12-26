---
title: 微塵を同時拡散し上下二つの循環路で取り除く
documentation_of: ../../daily/algorithm/AirPurifierDustSteps.hpp
---

空気清浄機が左端の連続二段にある。毎秒、各室の微塵の5分の1を通行可能な四近傍の各室へ同時に移し、次いで上室では反時計回り・下室では時計回りの外周循環で微塵を除去する。指定手数後の水準を求める。

## API

`air_purifier_dust_steps(a,upper,t)`。清浄機は (upper,0),(upper+1,0)、両位置の初期値は0。上側・下側に各1行以上の空間、幅2以上が必要。非負32ビット初期量。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AirPurifierDustSteps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=air_purifier_dust_steps({{0,0},{0,1},{0,0},{0,0}},1,1);
    assert(a[0][1]==1&&a[1][1]==0);
}
~~~
{% endraw %}

## 正当性

拡散は元盤の値から別の盤に移し、同時刻の流入を再拡散しない。循環は噴出口から外周をたどるごとに直前にあった量と交換すると、噴出口には濾過済みの0が入り、吸入口直前の量が除去される。

## 計算量・制約

$T$ 秒、$N=HW$ として時間 $O(N+TN)$、領域 $O(N)$。全量は64ビット。
