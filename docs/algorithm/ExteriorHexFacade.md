---
title: 六角形の建物で外から飾れる壁の長さを数える
documentation_of: ../../daily/algorithm/ExteriorHexFacade.hpp
---

六角格子上の建物の並びに対し、外から空地だけを通って到達できる壁の辺数を求める。建物に囲まれた中庭の壁は含めない。

## API

`exterior_hex_facade(building)`。1が建物。0始まりの偶数行は右にずれており、斜め隣は上下行の同列と一つ右の列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExteriorHexFacade.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(exterior_hex_facade({"11"})==10);
}
~~~
{% endraw %}

## 正当性

一周の外余白を付けて空地だけを六近傍探索する。探索が建物の隣面を見るたびに1を加える。中庭には到達しないため、その壁は自動的に除かれる。

## 計算量・制約

時間・空間 $O((H+2)(W+2))$。正の縦横なら $O(HW)$。
