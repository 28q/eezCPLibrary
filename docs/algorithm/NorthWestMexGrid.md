---
title: 行の左と列の上に見えない最小非負整数を置く格子を構成する
documentation_of: ../../daily/algorithm/NorthWestMexGrid.hpp
---

北西から埋める格子で、各セルに「同じ行の左側または同じ列の上側に現れない最小の非負整数」を書く。指定セルの値、または任意の長方部分を求める。

## API

`north_west_mex_cell(r,c)` と `north_west_mex_window(r,c,h,w)`。添字は0始まりで uint64。ウィンドウ末尾座標が uint64 に収まること。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NorthWestMexGrid.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(north_west_mex_cell(2,4)==6);
    assert(north_west_mex_window(1,1,2,2)[1][1]==0);
}
~~~
{% endraw %}

## 正当性

求める値は r XOR c。これは同じ行または同じ列を過去に戻しても現れない。より小さい v があれば、v と r XOR c の最上位相違bitでは r または c の片方だけが1。そちらの座標を v と他方座標のXORへ置き換えれば、より前の位置で v が現れる。従ってちょうど mex である。

## 計算量・制約

単点は時間・領域 $O(1)$、$H\times W$ の出力は時間・領域 $O(HW)$。
