---
title: 整数列の値置換で二多重集合の総和を一致させる最少変更数
documentation_of: ../../daily/algorithm/DiceSumEdits.hpp
---

両袋のサイコロの目は $1,\ldots,F$。各手で 1 個を任意の有効な目に変えられる。 両袋の目の和を等しくする最少変更数を求める。

## API

名前空間は `eez::daily`。`minimum_dice_sum_edits(p,q,faces)`。$F=0$、範囲外の目、または到達不能なら `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DiceSumEdits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_dice_sum_edits(A{2,3},A{6,6},6)==2);
}
~~~

## 正当性と計算量

小さい側の $x$ の変更は差を最大 $F-x$、大きい側では $x-1$ 縮められる。各選択で 0 からその最大値までどの縮小量も実現可能。利得の降順に並べて和が初期差に達した最初の個数が必要十分。

両袋の要素数の和 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
