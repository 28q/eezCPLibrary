---
title: 四隅以外に点を含まない最大の軸平行長方形を求める
documentation_of: ../../daily/algorithm/EmptyPointFrame.hpp
---

相異なる格子点列から四隅を選ぶ。閉長方形の辺上と内部にこの四点以外が一つもないものの最大面積を求める。

## API

`empty_point_frame(points)`。Cellの列がx、行がy。重複入力は拒否。面積は符号なし64bit。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EmptyPointFrame.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<Cell>a{{1,2},{4,2},{1,5},{4,5}};auto z=empty_point_frame(a);assert(z&&z->area==9);
}
~~~
{% endraw %}

## 正当性

xの昇順に走査する。右辺の上下端は同じx上の隣接二点でなければならない。両端yの直前のxが同じ、かつ間のyにおける最後のxがそれより小さい場合に限り、前の列を左辺とする空長方形になる。同一列の記録は候補を全て調べた後で更新する。

## 計算量・制約

時間 $O(N\log N)$、空間 $O(N)$。
