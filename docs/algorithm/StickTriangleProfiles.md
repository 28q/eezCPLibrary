---
title: 辺長を三本選んでできる三角形を角度別に数える
documentation_of: ../../daily/algorithm/StickTriangleProfiles.hpp
---

正整数の棒から異なる添字三本を選んで三角形の三辺に使う。同じ長さの棒も区別する。 鋭角・直角・鈍角三角形と、成立しない三つ組の個数を返す。

## API

`stick_triangle_profiles(lengths)` は4区分の64ビット個数を返す。辺は正32ビット、棒は300万本以下（計算は二乗時間）。点座標3点の角度分類とは異なる。

~~~cpp
#include "daily/algorithm/StickTriangleProfiles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,3,4,5}; auto c=stick_triangle_profiles(a); assert(c.right==1 && c.invalid==1 && c.obtuse==2);
}
~~~

## 正当性と計算量

辺を $a\le b\le c$ の順に扱う。$c\ge a+b$ では三角形が成立しない。残りは $c^2-b^2$ と $a^2$ の大小で鋭・直・鈍に分かれる。$a$ 固定で $b$ を増やすと各境界の $c$ の添字が右へしか進まないので、3本のポインタで線形に走査する。二乗和を直接足さないため最大32ビット辺でも桁あふれしない。

時間 $O(N^2)$、空間 $O(N)$。
