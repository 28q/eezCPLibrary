---
title: 最小の重複値の先頭二個を右位置に合併し、停止時の列を求める
documentation_of: ../../daily/algorithm/LeftmostEqualMergeNormalForm.hpp
---

正整数列で、最小の重複値 $x$ の一個目を消し、二個目を $2x$ に置き換える。この固定規則を重複がなくなるまで反復する。 残る元添字と値を元の順に返す。

## API

`leftmost_equal_merge_normal_form(values)`。正の64ビット値。倍化時だけオーバーフローを検出する。

~~~cpp
#include "daily/algorithm/LeftmostEqualMergeNormalForm.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,1,3,1,1};auto z=leftmost_equal_merge_normal_form(a);assert(z.size()==2 && z[0].first==2 && z[1].second==4);
}
~~~

## 正当性と計算量

値は合併で真に増えるので、値の昇順に一度ずつ処理する。同じ値の全元添字を整列し、左から二個ずつ組んで大きい添字を倍化後の値のバケツに送る。奇数個なら最後だけが残る。

時間 $O(N\log N)$、空間 $O(N)$。合併のたびに生存数が一つ減る。
