---
title: 行列別のAND・OR目標に一致する64ビット盤を構成する
documentation_of: ../../daily/algorithm/BitwiseMarginBoard.hpp
---

各行・各列に指定された演算（ビットANDまたはOR）で集約すると指定値になる、符号なし64ビット整数の長方形盤を一つ求める。

## API

`bitwise_margin_board(row_op, col_op, row_target, col_target)`。演算は A/O。行数・列数とも正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BitwiseMarginBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto m=bitwise_margin_board("AO","OA",{0,1},{1,0}); assert(m);
}
~~~
{% endraw %}

## 正当性

各ビットで AND=1・OR=0 の線は全セルを強制し、それ以外は指定ビットを少なくとも一つ要求する。強制値が衝突すれば不可能。自由な行列がともに2本以上なら市松模様で各線を両色にする。自由行が1本だけなら、各列の要求が未達ならその値、達成済みならその行の要求値を割り当てる。自由列1本も対称で、最後に全線の集約を照合する。

## 計算量・制約

時間 $O(64HW)$、空間 $O(HW)$。ビット間には依存がない。
