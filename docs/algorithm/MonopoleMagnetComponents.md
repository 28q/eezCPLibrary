---
title: 磁石を通せる行列の黒区間条件を判定して必要個数を求める
documentation_of: ../../daily/algorithm/MonopoleMagnetComponents.hpp
---

黒白盤に対し、各行各列の黒セルが空または連続区間を成し、さらに空行が存在することと空列が存在することが同値かを判定する。条件を満たすとき黒の4連結成分数を求める。

## API

`monopole_magnet_components(g)`。0=白・1=黒、縦横正。すべて白でも0個として適格。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonopoleMagnetComponents.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(monopole_magnet_components({"100","010","001"})==3);
    assert(!monopole_magnet_components({"101"}));
}
~~~
{% endraw %}

## 正当性

各行・列の黒区間の開始を数えることで区間条件が判定できる。空行だけがある、または空列だけがある場合は行列両方向の配置条件と矛盾する。適格盤では黒の各連結成分に1個必要で、それぞれを1個で覆える。

## 計算量・制約

時間・領域 $O(HW)$。
