---
title: 上端・下端から伸びるピンの形状対で重ならない組を数える
documentation_of: ../../daily/algorithm/ComplementaryPinProfiles.hpp
---

同じ寸法の0/1断面図で、上端が1・下端が0で連続ピンが下へ伸びる上型と、その上下逆の下型を与える。平行移動や回転をせず重ねて、どの列でもピンが重ならない上型・下型の組を数える。

## API

`complementary_pin_profiles(diagrams)`。各図は0/1文字。最低2行1列。等しい形の入力は別個の品として数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ComplementaryPinProfiles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<Bits> s{{"11","10","00"},{"00","01","11"}}; auto v=complementary_pin_profiles(s); assert(v.total==1);
}
~~~
{% endraw %}

## 正当性

上下のピンは各列で基部から連続するため、各列の内側高さ2個の和が内部高さH−2以下であることと重ならないことが同値。この条件を全列で満たす異種の組を列挙する。

## 計算量・制約

上型 $A$ 個、下型 $B$ 個に対して時間 $O((A+B)HW+ABW)$、空間 $O((A+B)W)$。
