---
title: 各列の上端から黒く塗り、黒の横隣にある白マスの得点を最大化する
documentation_of: ../../daily/algorithm/PaintedSkylineBoundaryScore.hpp
---

列ごとに上から連続する任意の個数のセルを黒にする。左右の少なくとも一方に黒がある白セルの重みを一度ずつ合計するときの最大得点を求める。

## API

`painted_skyline_boundary_score(weights)`。空の列・全黒の列も選べる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PaintedSkylineBoundaryScore.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(painted_skyline_boundary_score({{5,8}})==8);
}
~~~
{% endraw %}

## 正当性

左隣の高さ x、中央 y、右隣 z なら中央の得点は列累積和 P(max(x,y,z))−P(y)。直前2高さのDPから次へ移す際、x≤z では x に依らない増分、x>z では z に依らない増分である。x の前方/後方最大で各遷移を定数時間にする。

## 計算量・制約

時間 $O(WH^2)$、空間 $O(H^2)$。H,W は200以下。
