---
title: 一度だけ列を並べ替えた盤の最大全黒長方形
documentation_of: ../../daily/algorithm/SolidRectangleColumnShuffle.hpp
---

二値盤の列に同じ一つの順列を全行で適用する。並べ替え後に作れる黒だけの最大面積長方形と、具体的な列順を求める。

## API

`solid_rectangle_column_shuffle(P)`（名前空間 `eez::daily::board`）

`columns[j]` は新しい列 $j$ に置く元の列。半開行区間 `[top,bottom)` と列区間 `[0,width)` が証拠。盤が全白なら面積0。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SolidRectangleColumnShuffle.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=solid_rectangle_column_shuffle({"101","111"}); assert(p.area==4);
}
~~~
{% endraw %}

## 判定の根拠

下端を固定し各列に連続する黒の高さを求める。高さ上位 $k$ 列を左に並べれば、幅 $k$ の最良値はその最小高さとの積。全ての下端と幅を比較し、一つの達成順列を保存する。

## 計算量と契約

時間 $O(HW\log(W+1))$、返値を含む追加領域 $O(W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
