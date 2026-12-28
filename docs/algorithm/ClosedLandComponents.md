---
title: 外周に達しない陸地だけの成分・面積・所属をまとめて求める
documentation_of: ../../daily/algorithm/ClosedLandComponents.hpp
---

陸と水の二値格子を与える。四近傍の陸だけを使ってどの盤外辺にも達しない陸成分を列挙し、各面積・総セル数・各セルの成分番号を求める。

## API

`closed_land_components(bits)`。APIでは1が陸。0が陸の入力は反転して渡す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ClosedLandComponents.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("000");b.emplace_back("010");b.emplace_back("000"); auto z=closed_land_components(b);assert(z.area.size()==1 && z.total==1);
}
~~~
{% endraw %}

## 正当性

四近傍成分ごとに全セルを探索し、端に一度でも触れた成分は全体を除く。残りのセルだけに成分番号を付ける。

## 計算量・制約

時間・空間 $O(HW)$。
