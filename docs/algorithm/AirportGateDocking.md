---
title: 未割当整数枠への個別上限付き逐次割当の最長接頭辞
documentation_of: ../../daily/algorithm/AirportGateDocking.hpp
---

## 問題

機体ごとに利用できるゲートが 1 から指定上限までである。ゲート再利用なしで、最初に着陸不能になるまでに処理できる最長接頭列を求める。

## API

`airport_gate_docking(gates,max_gate)` は処理できた各機体の割当ゲート列を返す。

ゲートは1始まり。上限0の機体はどこにも入れない。途中の機体を飛ばせない。

## 計算量

G はゲート数、N は機体数。 時間 $O(G+N\alpha(G+2))$、領域 $O(G+N)$。

## なぜ正しいか

各機体を空いている最大の適格ゲートに割り当てると、より厳しい上限の将来の機体に低いゲートを温存できる。連続使用済み区間を併合すると次に空くゲートを高速に引ける。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AirportGateDocking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=airport_gate_docking(3,std::vector<int>{2,2,2}); assert(a.size()==2 && a[0]==2 && a[1]==1);
}
~~~
{% endraw %}
