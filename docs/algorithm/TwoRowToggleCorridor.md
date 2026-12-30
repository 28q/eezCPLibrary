---
title: 2×W の二値格子のセル反転と対角端点間連結性
documentation_of: ../../daily/algorithm/TwoRowToggleCorridor.hpp
---

幅 W の二段通路の各マスを順に閉鎖・開放する。各変更後、左上から右下まで四近傍で通り抜けられるかを判定する。

## API

`TwoRowToggleCorridor(width)` は全開で開始する。`toggle(Cell)` と `connected()` は現在の可否を返す。端点も閉鎖可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoRowToggleCorridor.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    TwoRowToggleCorridor m(3); assert(m.toggle({0,1}) && !m.toggle({1,2}));
}
~~~
{% endraw %}

## 正当性

上下の閉鎖マスが同じ列または隣列なら障壁になる。逆にそのような対がなければ、上段で前進し、障害物の直前に下段へ降りて通過できる（下段も同様）。端点が開き、障壁がないことが必要十分。

## 計算量・制約

構築・空間 $O(W)$、更新と判定 $O(1)$。
