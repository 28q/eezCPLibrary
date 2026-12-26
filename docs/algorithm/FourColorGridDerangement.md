---
title: 元の全セルを変えながら隣接セルを異色に塗り直す
documentation_of: ../../daily/algorithm/FourColorGridDerangement.hpp
---

A,B,C,D の長方形盤を同じ4色で塗り直す。全セルが元と別色で、辺を共有するどの2セルも異色となる盤を一つ構成する。

## API

`four_color_grid_derangement(g)`。最少変更の問題ではなく全セルを必ず変更する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FourColorGridDerangement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=four_color_grid_derangement({"AA"});
    assert(b[0][0]!='A' && b[0][1]!='A' && b[0][0]!=b[0][1]);
}
~~~
{% endraw %}

## 正当性

行優先に塗ると、使用禁止は元色、上の確定色、左の確定色の高々3色。4色のうち常に1色以上が残り、すべての隣接辺は後から塗られる側で一度検査される。

## 計算量・制約

時間・出力領域 $O(HW)$。
