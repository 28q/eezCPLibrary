---
title: 円筒を選んで積み、側面と上から見える面の面積を最大化する
documentation_of: ../../daily/algorithm/ExposedCylinderSyrup.hpp
---

底面半径と高さが既知の円筒から $K$ 個を選び、大きい半径のものから下に積める。側面全てと、上方向に露出する水平面を数える。 面積を $\pi$ で割った最大整数値と、選んだ元添字を返す。

## API

`exposed_cylinder_syrup(cylinders,k)`。半径と高さは各100万以下、件数100万以下。負でない寸法に対応し、$K>N$ は解なし。

~~~cpp
#include "daily/algorithm/ExposedCylinderSyrup.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,1},{1,4} }; auto z=exposed_cylinder_syrup(a,2); assert(z && z->area_over_pi==16);
}
~~~

## 正当性と計算量

水平面の露出は最大半径 $r$ の円面積に等しい。最大半径の代表を半径順の最後の品に固定すれば、残りは直前までの品の側面 $2rh$ の上位 $K-1$ 個を選ぶだけ。等しい半径も元番号を二次キーとして代表を一意にできる。

時間 $O(N\log N)$、空間 $O(N)$。
