---
title: 隣接2×2に同じ整数を加えて目標行列にする
documentation_of: ../../daily/algorithm/AdjacentSquareUnitEdits.hpp
---

整数行列2枚に対し、任意の隣接2×2の4セルへ同時に1または−1を加える。初期行列を目標に一致させる最少手数と、同じ場所の連続操作をまとめた操作表を求める。

## API

`adjacent_square_unit_edits(a,b)`。同形の32ビット整数盤。最少手数は符号なし64ビット、符号付きの操作表は64ビット。収まらないときは例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AdjacentSquareUnitEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=adjacent_square_unit_edits({{1,0},{0,0}},{{4,3},{3,3}});
    assert(p&&p->steps==3);
}
~~~
{% endraw %}

## 正当性

セル(i,j)に寄与する2×2のうち、左上が(i,j)以外のものは行優先で既に決定している。したがってそこでの符号付き回数は強制される。最終行・列で不整合が出れば不可能。各場所の正味回数は一意で、逆符号の相殺は余分なので絶対値和が最少となる。

## 計算量・制約

非空盤で時間 $O(HW)$、領域 $O(HW)$（操作表込み）。入力の両寸法は正。
