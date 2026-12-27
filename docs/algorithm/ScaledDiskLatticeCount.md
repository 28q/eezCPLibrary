---
title: 固定小数で与えた円盤内の整数格子点を丸めず数える
documentation_of: ../../daily/algorithm/ScaledDiskLatticeCount.hpp
---

中心・半径を共通分母Sの整数分子で与えた閉円盤について、内部または円周上にある整数座標点の数を求める。

## API

`scaled_disk_lattice_count(x,y,r,scale,column_limit=2000000)`。分子の絶対値は10⁹以下、scale>0。半径0も可能。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ScaledDiskLatticeCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(scaled_disk_lattice_count(5,5,8,10)==4);
}
~~~
{% endraw %}

## 正当性

各整数x列について横の変位の二乗を半径二乗から引く。残差の切捨て整数平方根が中心から上下へ伸びる分子の上限なので、負座標にも対応する切上げ・切捨て除算で縦の整数座標の本数が正確に決まる。

## 計算量・制約

円に届く整数列数を $C$、半径分子を $R$ として時間 $O(C\log(R+2))$、空間 $O(1)$。
