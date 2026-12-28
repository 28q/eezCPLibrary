---
title: 既知の船体への損傷更新後に生存する船の数を返す
documentation_of: ../../daily/algorithm/FleetDamageRegister.hpp
---

水・無傷船体・損傷船体の盤について船体の四連結成分を一隻とする。無傷セル一個以上の船の総数を求め、その後の点攻撃でも更新する。

## API

`FleetDamageRegister(board)` の `afloat(),hit(cell)`。水はドット、無傷x、損傷@。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FleetDamageRegister.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("x@");FleetDamageRegister z(b);assert(z.afloat()==1&&z.hit({0,0})&&z.afloat()==0);
}
~~~
{% endraw %}

## 正当性

船体位置は変わらないので先に各成分に番号を付ける。無傷セル数が1から0になったときだけ生存数を1減らし、同じ点への再指定は無視する。

## 計算量・制約

構築 $O(HW)$、更新・照会 $O(1)$、空間 $O(HW)$。
