---
title: 単位立方体の直交投影面積が指定値になる向きを構成する
documentation_of: ../../daily/algorithm/CubeShadowOrientation.hpp
---

中心が原点の単位立方体と目標面積Aに対し、xz平面への直交影の面積がAになる三本の半軸を求める。

## API

`cube_shadow_orientation(area)`。1から√3まで。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CubeShadowOrientation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=cube_shadow_orientation(1);assert(std::abs(a[0][0]-0.5L)<1e-9L);
}
~~~
{% endraw %}

## 正当性

単位立方体の直交投影面積は三軸単位ベクトルの鉛直成分の絶対値和。まずz軸回りに45度まで回して1..√2を覆う。さらにx軸回りの角tで面積は√2 cos t+sin tとなり、最初の極大√3まで単調。

## 計算量・制約

二分回数80の $O(1)$ 時間・空間。浮動小数。
