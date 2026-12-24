---
title: 下方へ一段ずつ広がる三角形反転の最小操作列
documentation_of: ../../daily/algorithm/CascadeTriangleToggle.hpp
---

あるセルを押すと、そのセルおよび $d$ 行下で横方向に左右 $d$ 以内の全セルが反転する。この操作で二値盤 $P$ を $Q$ に変える最少操作列を求める。

## API

`cascade_triangle_toggle(P,Q)`（名前空間 `eez::daily::board`）

二つの盤は同形で `'0','1'` のみ。三角形は盤外では切り取る。返値は押す座標で、各セル高々一回。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CascadeTriangleToggle.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=cascade_triangle_toggle({"000","000"},{"010","111"}); assert(p.size()==1 && (p[0]==Cell{0,1}));
}
~~~
{% endraw %}

## 判定の根拠

上から走査すると、過去の押下による当該行の反転が決まる。この行の不一致セルを押すことが必要十分で下行の操作では代用できない。各三角形の左右の境界を次行へ一つずつ広げ、区間の反転を差分で集計する。

## 計算量と契約

時間 $O(HW+H)$、返値を除く追加領域 $O(W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
